      * ==================================================================
      * COPYBOOK : EXPO018L - APAC OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO018L.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(12).
           05  EXPO-VESSEL-NAME           PIC X(40).
           05  EXPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPO-APPROVED-FLAG         PIC X.
           05  EXPO-COUNTRY-CODE          PIC X(2).
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-SURVEYOR-REF          PIC X(12).
           05  EXPO-EFFECTIVE-DATE        PIC 9(8).
           05  EXPO-EFFECTIVE-DATE-R REDEFINES EXPO-EFFECTIVE-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-CREATED-TS            PIC X(26).
           05  EXPO-BROKER-REF            PIC X(14).
           05  EXPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPO-FILLER          PIC X(37).
