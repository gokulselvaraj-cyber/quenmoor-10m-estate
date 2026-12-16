      * ==================================================================
      * COPYBOOK : RESR07U7 - GULF1REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR07U7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(16).
           05  RESR-PORT-OF-LOADING       PIC X(5).
           05  RESR-VESSEL-NAME           PIC X(40).
           05  RESR-TREATY-REF            PIC X(12).
           05  RESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESR-BROKER-REF            PIC X(14).
           05  RESR-CREATED-TS            PIC X(26).
           05  RESR-EXPIRY-DATE           PIC 9(8).
           05  RESR-EXPIRY-DATE-R REDEFINES RESR-EXPIRY-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-FILLER          PIC X(23).
