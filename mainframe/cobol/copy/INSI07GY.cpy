      * ==================================================================
      * COPYBOOK : INSI07GY - IBERIA1INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI07GY.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-REMARKS               PIC X(120).
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(26).
