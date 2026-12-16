      * ==================================================================
      * COPYBOOK : EXPO03GL - GULF OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO03GL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(12).
           05  EXPO-EFFECTIVE-DATE        PIC 9(8).
           05  EXPO-EFFECTIVE-DATE-R REDEFINES EXPO-EFFECTIVE-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-APPROVED-FLAG         PIC X.
           05  EXPO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPO-CARGO-CLASS           PIC X(4).
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-CANCELLED-FLAG        PIC X.
           05  EXPO-LINE-COUNT            PIC S9(9) COMP.
           05  EXPO-SETTLEMENT-DATE       PIC 9(8).
           05  EXPO-SETTLEMENT-DATE-R REDEFINES EXPO-SETTLEMENT-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPO-COUNTRY-CODE          PIC X(2).
           05  EXPO-FILLER          PIC X(37).
