      * ==================================================================
      * COPYBOOK : INSI01WY - AMER INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI01WY.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-REMARKS               PIC X(120).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-PERIL-CODE            PIC X(4).
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-FILLER          PIC X(26).
