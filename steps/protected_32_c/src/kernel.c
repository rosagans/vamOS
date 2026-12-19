

void done();

void kernel_entry() {
    *((short int*) 0xb8000) = 0x4141;
    done();
}