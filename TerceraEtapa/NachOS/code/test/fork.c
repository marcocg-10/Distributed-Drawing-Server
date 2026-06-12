void hijo(int dummy);

int main() {
  int i;
  Fork(hijo);

  for (i = 0; i < 5; i++) {
    Write("padre", 6, 1);
    Yield();
  }
  Exit(0);
}

void hijo(int dummy) {
  int i;
  for (i = 0; i < 5; i++) {
    Write("hijo", 5, 1);
    Yield();
  }
}
