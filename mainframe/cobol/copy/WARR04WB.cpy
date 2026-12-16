      * ==================================================================
      * COPYBOOK : WARR04WB - LEVANT REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR04WB.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(12).
           05  WARR-BROKER-REF            PIC X(14).
           05  WARR-EFFECTIVE-DATE        PIC 9(8).
           05  WARR-EFFECTIVE-DATE-R REDEFINES WARR-EFFECTIVE-DATE.
               10  WARR-YYYY  PIC 9(4).
               10  WARR-MM    PIC 99.
               10  WARR-DD    PIC 99.
           05  WARR-CARGO-CLASS           PIC X(4).
           05  WARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARR-PORT-OF-DISCHARGE     PIC X(5).
           05  WARR-CREATED-TS            PIC X(26).
           05  WARR-TREATY-REF            PIC X(12).
           05  WARR-COUNTRY-CODE          PIC X(2).
           05  WARR-VOYAGE-REF            PIC X(16).
           05  WARR-FILLER          PIC X(27).
