      * ==================================================================
      * COPYBOOK : WARI05RZ - APAC1INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI05RZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(16).
           05  WARI-EFFECTIVE-DATE        PIC 9(8).
           05  WARI-EFFECTIVE-DATE-R REDEFINES WARI-EFFECTIVE-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-VOYAGE-REF            PIC X(16).
           05  WARI-REMARKS               PIC X(120).
           05  WARI-CARGO-CLASS           PIC X(4).
           05  WARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-QUANTITY              PIC S9(9) COMP.
           05  WARI-CURRENCY-CODE         PIC X(3).
           05  WARI-PORT-OF-DISCHARGE     PIC X(5).
           05  WARI-FILLER          PIC X(39).
