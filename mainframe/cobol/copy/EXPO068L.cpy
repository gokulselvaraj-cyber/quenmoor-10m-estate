      * ==================================================================
      * COPYBOOK : EXPO068L - AMER1OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO068L.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(12).
           05  EXPO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPO-LIEN-FLAG             PIC X.
           05  EXPO-LINE-COUNT            PIC S9(9) COMP.
           05  EXPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPO-CONTACT-EMAIL         PIC X(80).
           05  EXPO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-REMARKS               PIC X(120).
           05  EXPO-SETTLEMENT-DATE       PIC 9(8).
           05  EXPO-SETTLEMENT-DATE-R REDEFINES EXPO-SETTLEMENT-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-PORT-OF-LOADING       PIC X(5).
           05  EXPO-FILLER          PIC X(37).
