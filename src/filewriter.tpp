template <typename T>
void FileWriter::print(const vector<T>& vec) {
    for (int i = 0; i < vec.size(); ++i) {
        cout << std::left;
        cout << setw(format[0]) << vec[0]
             << "  " << setw(format[1]) << vec[1]
             << "  " << setw(format[2]) << vec[2]
             << "  " << setw(format[3]) << vec[3]
             << "  " << setw(format[4]) << vec[4]
             << endl;
    }
}