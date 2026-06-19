#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include "wavfile.h"
using namespace std;

// Function prototypes
void allocateArray(unsigned char*& arr, int size);
void deallocateArray(unsigned char*& arr);
void printArray(const unsigned char* arr, int size);
unsigned char* doubleArray(const unsigned char* original, int originalSize, int& newSize);
unsigned char* shrinkArray(const unsigned char* original, int originalSize, int& newSize);
void fillWithMean(const unsigned char* in, int inSize, unsigned char* out, int N);
void readFromFile(const char* fileName, unsigned char*& arr, int& size, int& samplingRate);
void upSampleAudio(const char* inputFile, const char* outputFile);
void downSampleAudio(const char* inputFile, const char* outputFile);
void movingAverageFilter(const char* inputFile, const char* outputFile, int N);
unsigned char* mergeArrays(const unsigned char* arr1, int size1, const unsigned char* arr2, int size2, int& mergedSize);
void mixAudioFiles(const char* file1, const char* file2, const char* outputFile1, const char* outputFile2);
void displayMenu();
void showSongs();

// Song list
const char* SONGS[] = {
    "sallimono.wav",
    "dhani.wav",
    "song.wav"
};

// 1. Allocate Memory
void allocateArray(unsigned char*& arr, int size) {
    arr = new unsigned char[size];
}

// 2. Deallocate Memory
void deallocateArray(unsigned char*& arr) {
    if (arr != nullptr) {
        delete[] arr;
        arr = nullptr;
    }
}

// 3. Print Array
void printArray(const unsigned char* arr, int size) {
    if (arr == nullptr || size <= 0) {
        cout << "Array is empty!" << endl;
        return;
    }
    cout << "{";
    int printSize = (size > 10) ? 10 : size;
    for (int i = 0; i < printSize; i++) {
        cout << (int)arr[i];
        if (i < printSize - 1) cout << ", ";
    }
    if (size > 10) cout << ", ...";
    cout << "}";
}

// 4. Double Array
unsigned char* doubleArray(const unsigned char* original, int originalSize, int& newSize) {
    newSize = originalSize * 2;
    unsigned char* doubled = nullptr;
    allocateArray(doubled, newSize);
    for (int i = 0; i < originalSize; i++) {
        doubled[2 * i] = original[i];
        doubled[2 * i + 1] = original[i];
    }
    return doubled;
}

// 5. Shrink Array
unsigned char* shrinkArray(const unsigned char* original, int originalSize, int& newSize) {
    newSize = (originalSize + 1) / 2;
    unsigned char* shrunk = nullptr;
    allocateArray(shrunk, newSize);
    for (int i = 0; i < originalSize; i += 2) {
        shrunk[i / 2] = original[i];
    }
    return shrunk;
}

// 6. Fill with Mean
void fillWithMean(const unsigned char* in, int inSize, unsigned char* out, int N) {
    for (int i = 0; i < inSize; i++) {
        int sum = 0;
        int count = 0;
        int start = (i - N < 0) ? 0 : i - N;
        int end = (i + N >= inSize) ? inSize - 1 : i + N;
        for (int j = start; j <= end; j++) {
            sum += in[j];
            count++;
        }
        out[i] = static_cast<unsigned char>(sum / count);
    }
}

// 7. Read from File
void readFromFile(const char* fileName, unsigned char*& arr, int& size, int& samplingRate) {
    deallocateArray(arr);
    size = 100000;
    char* fileNameCopy = new char[strlen(fileName) + 1];
    strcpy(fileNameCopy, fileName);
    bool success = readWavFile(fileNameCopy, arr, size, samplingRate);
    delete[] fileNameCopy;
    if (!success) {
        arr = nullptr;
        size = 0;
        samplingRate = 0;
    }
}

// 8. Up Sample Audio
void upSampleAudio(const char* inputFile, const char* outputFile) {
    unsigned char* originalData = nullptr;
    int originalSize = 100000;
    int samplingRate = 0;
    readFromFile(inputFile, originalData, originalSize, samplingRate);
    if (originalData != nullptr && originalSize > 0) {
        int newSize;
        unsigned char* doubledData = doubleArray(originalData, originalSize, newSize);
        char* outputCopy = new char[strlen(outputFile) + 1];
        strcpy(outputCopy, outputFile);
        bool success = writeWavFile(outputCopy, doubledData, newSize, samplingRate * 2);
        if (success) {
            cout << "\n✅ Created: " << outputFile << " (Faster, Higher Pitch)" << endl;
        }
        deallocateArray(doubledData);
        delete[] outputCopy;
    }
    deallocateArray(originalData);
}

// 9. Down Sample Audio
void downSampleAudio(const char* inputFile, const char* outputFile) {
    unsigned char* originalData = nullptr;
    int originalSize = 100000;
    int samplingRate = 0;
    readFromFile(inputFile, originalData, originalSize, samplingRate);
    if (originalData != nullptr && originalSize > 0) {
        int newSize;
        unsigned char* shrunkData = shrinkArray(originalData, originalSize, newSize);
        char* outputCopy = new char[strlen(outputFile) + 1];
        strcpy(outputCopy, outputFile);
        bool success = writeWavFile(outputCopy, shrunkData, newSize, samplingRate / 2);
        if (success) {
            cout << "\n✅ Created: " << outputFile << " (Slower, Lower Pitch)" << endl;
        }
        deallocateArray(shrunkData);
        delete[] outputCopy;
    }
    deallocateArray(originalData);
}

// 10. Moving Average Filter
void movingAverageFilter(const char* inputFile, const char* outputFile, int N) {
    unsigned char* originalData = nullptr;
    int originalSize = 100000;
    int samplingRate = 0;
    readFromFile(inputFile, originalData, originalSize, samplingRate);
    if (originalData != nullptr && originalSize > 0) {
        unsigned char* filteredData = nullptr;
        allocateArray(filteredData, originalSize);
        fillWithMean(originalData, originalSize, filteredData, N);
        char* outputCopy = new char[strlen(outputFile) + 1];
        strcpy(outputCopy, outputFile);
        bool success = writeWavFile(outputCopy, filteredData, originalSize, samplingRate);
        if (success) {
            cout << "\n✅ Created: " << outputFile << " (Filter N=" << N << ")" << endl;
        }
        deallocateArray(filteredData);
        delete[] outputCopy;
    }
    deallocateArray(originalData);
}

// 11. Merge Arrays
unsigned char* mergeArrays(const unsigned char* arr1, int size1, const unsigned char* arr2, int size2, int& mergedSize) {
    mergedSize = size1 + size2;
    unsigned char* merged = nullptr;
    allocateArray(merged, mergedSize);
    int i = 0, j = 0, k = 0;
    while (i < size1 && j < size2) {
        merged[k++] = arr1[i++];
        merged[k++] = arr2[j++];
    }
    while (i < size1) merged[k++] = arr1[i++];
    while (j < size2) merged[k++] = arr2[j++];
    return merged;
}

// Mix Two Audio Files
void mixAudioFiles(const char* file1, const char* file2, const char* outputFile1, const char* outputFile2) {
    unsigned char* data1 = nullptr;
    unsigned char* data2 = nullptr;
    int size1 = 100000;
    int size2 = 100000;
    int rate1 = 0, rate2 = 0;
    readFromFile(file1, data1, size1, rate1);
    readFromFile(file2, data2, size2, rate2);
    if (data1 != nullptr && data2 != nullptr && size1 > 0 && size2 > 0) {
        int mergedSize;
        unsigned char* mergedData = mergeArrays(data1, size1, data2, size2, mergedSize);
        char* out1Copy = new char[strlen(outputFile1) + 1];
        char* out2Copy = new char[strlen(outputFile2) + 1];
        strcpy(out1Copy, outputFile1);
        strcpy(out2Copy, outputFile2);
        bool success1 = writeWavFile(out1Copy, mergedData, mergedSize, rate1);
        bool success2 = writeWavFile(out2Copy, mergedData, mergedSize, rate2);
        if (success1 && success2) {
            cout << "\n✅ Created: " << outputFile1 << " and " << outputFile2 << endl;
        }
        deallocateArray(mergedData);
        delete[] out1Copy;
        delete[] out2Copy;
    }
    deallocateArray(data1);
    deallocateArray(data2);
}

// Test with small array
void testWithSmallArray() {
    cout << "\n🔬 TESTING ARRAY FUNCTIONS:" << endl;
    unsigned char test[] = { 4,2,1,9,1,3,6 };
    int size = 7;
    cout << "Original: "; printArray(test, size); cout << endl;

    int newSize;
    unsigned char* doubled = doubleArray(test, size, newSize);
    cout << "Doubled:  "; printArray(doubled, newSize); cout << endl;
    deallocateArray(doubled);

    unsigned char* shrunk = shrinkArray(test, size, newSize);
    cout << "Shrunk:   "; printArray(shrunk, newSize); cout << endl;
    deallocateArray(shrunk);

    unsigned char mean[7];
    fillWithMean(test, size, mean, 1);
    cout << "Mean N=1: "; printArray(mean, 7); cout << endl;
}

// Show available songs
void showSongs() {
    cout << "\n AVAILABLE SONGS:" << endl;
    cout << "   1. " << SONGS[0] << endl;
    cout << "   2. " << SONGS[1] << endl;
    cout << "   3. " << SONGS[2] << endl;
}

// Display Menu
void displayMenu() {
    cout << "\n                        " << endl;
    cout << "     MUSIC DJ SYSTEM      " << endl;
    cout << "                          " << endl;
    cout << " 1. Test array functions  " << endl;
    cout << " 2. Read audio file       " << endl;
    cout << " 3. Up sample (faster)    " << endl;
    cout << " 4. Down sample (slower)  " << endl;
    cout << " 5. Moving average        " << endl;
    cout << " 6. Mix two files         " << endl;
    cout << " 7. Play audio            " << endl;
    cout << " 8. Exit                  " << endl;
    cout << "                           " << endl;
    cout << "Choice: ";
}

// Main
int main() {
    int choice;
    int songNum, songNum2, N;
    char fileName[100], outputFile[100], file1[100], file2[100];

    cout << "🎵 Welcome to Music DJ System! 🎵" << endl;

    do {
        displayMenu();
        cin >> choice;

        if (choice == 1) {
            testWithSmallArray();
        }
        else if (choice == 2) {
            showSongs();
            cout << "Select song (1-3): ";
            cin >> songNum;

            if (songNum >= 1 && songNum <= 3) {
                strcpy(fileName, SONGS[songNum - 1]);

                unsigned char* data = nullptr;
                int size = 100000;
                int rate = 0;
                readFromFile(fileName, data, size, rate);

                if (data != nullptr) {
                    cout << "\n✅ File: " << fileName << endl;
                    cout << "📊 Sampling rate: " << rate << " Hz" << endl;
                    cout << "📊 Data (first 10): ";
                    printArray(data, size);
                    cout << endl;
                    deallocateArray(data);
                }
            }
            else {
                cout << "Invalid song number!" << endl;
            }
        }
        else if (choice == 3) {
            showSongs();
            cout << "Select song to upsample (1-3): ";
            cin >> songNum;

            if (songNum >= 1 && songNum <= 3) {
                strcpy(fileName, SONGS[songNum - 1]);

                // Create output filename automatically
                char baseName[100];
                strcpy(baseName, fileName);
                char* dot = strchr(baseName, '.');
                if (dot) *dot = '\0';
                sprintf(outputFile, "%s_upsampled.wav", baseName);

                cout << "Output file: " << outputFile << " (auto-generated)" << endl;
                upSampleAudio(fileName, outputFile);
            }
            else {
                cout << "Invalid song number!" << endl;
            }
        }
        else if (choice == 4) {
            showSongs();
            cout << "Select song to downsample (1-3): ";
            cin >> songNum;

            if (songNum >= 1 && songNum <= 3) {
                strcpy(fileName, SONGS[songNum - 1]);

                char baseName[100];
                strcpy(baseName, fileName);
                char* dot = strchr(baseName, '.');
                if (dot) *dot = '\0';
                sprintf(outputFile, "%s_downsampled.wav", baseName);

                cout << "Output file: " << outputFile << " (auto-generated)" << endl;
                downSampleAudio(fileName, outputFile);
            }
            else {
                cout << "Invalid song number!" << endl;
            }
        }
        else if (choice == 5) {
            showSongs();
            cout << "Select song to filter (1-3): ";
            cin >> songNum;

            if (songNum >= 1 && songNum <= 3) {
                strcpy(fileName, SONGS[songNum - 1]);

                cout << "Enter N value (1,3,5,15,100): ";
                cin >> N;

                char baseName[100];
                strcpy(baseName, fileName);
                char* dot = strchr(baseName, '.');
                if (dot) *dot = '\0';
                sprintf(outputFile, "%s_filtered_N%d.wav", baseName, N);

                cout << "Output file: " << outputFile << " (auto-generated)" << endl;
                movingAverageFilter(fileName, outputFile, N);
            }
            else {
                cout << "Invalid song number!" << endl;
            }
        }
        else if (choice == 6) {
            cout << "\n🎵 FIRST SONG:" << endl;
            showSongs();
            cout << "Select first song (1-3): ";
            cin >> songNum;

            cout << "\n🎵 SECOND SONG:" << endl;
            showSongs();
            cout << "Select second song (1-3): ";
            cin >> songNum2;

            if (songNum >= 1 && songNum <= 3 && songNum2 >= 1 && songNum2 <= 3) {
                strcpy(file1, SONGS[songNum - 1]);
                strcpy(file2, SONGS[songNum2 - 1]);

                sprintf(outputFile, "mixed1_%d_%d.wav", songNum, songNum2);
                sprintf(fileName, "mixed2_%d_%d.wav", songNum, songNum2);

                cout << "Output files: " << outputFile << " and " << fileName << endl;
                mixAudioFiles(file1, file2, outputFile, fileName);
            }
            else {
                cout << "Invalid song number!" << endl;
            }
        }
        else if (choice == 7) {
            showSongs();
            cout << "Select song to play (1-3): ";
            cin >> songNum;

            if (songNum >= 1 && songNum <= 3) {
                strcpy(fileName, SONGS[songNum - 1]);
                cout << "Playing: " << fileName << endl;
                playWavFile(fileName);
            }
            else {
                cout << "Invalid song number!" << endl;
            }
        }
    } while (choice != 8);

    cout << "👋 Goodbye!" << endl;
    return 0;
}
