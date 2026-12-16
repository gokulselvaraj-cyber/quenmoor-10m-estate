      * ==================================================================
      * COPYBOOK : EXPO040L - BALTIC OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO040L.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(10).
           05  EXPO-VOYAGE-REF            PIC X(16).
           05  EXPO-PORT-OF-LOADING       PIC X(5).
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-LIEN-FLAG             PIC X.
           05  EXPO-SETTLEMENT-DATE       PIC 9(8).
           05  EXPO-SETTLEMENT-DATE-R REDEFINES EXPO-SETTLEMENT-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-APPROVED-FLAG         PIC X.
           05  EXPO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPO-SURVEYOR-REF          PIC X(12).
           05  EXPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPO-CREATED-BY            PIC X(12).
           05  EXPO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPO-EXPIRY-DATE           PIC 9(8).
           05  EXPO-EXPIRY-DATE-R REDEFINES EXPO-EXPIRY-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-FILLER          PIC X(37).
