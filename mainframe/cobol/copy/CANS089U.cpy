      * ==================================================================
      * COPYBOOK : CANS089U - GULF1STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS089U.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(10).
           05  CANS-VOYAGE-REF            PIC X(16).
           05  CANS-EFFECTIVE-DATE        PIC 9(8).
           05  CANS-EFFECTIVE-DATE-R REDEFINES CANS-EFFECTIVE-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-PORT-OF-LOADING       PIC X(5).
           05  CANS-STATUS-CODE           PIC X(3).
           05  CANS-CARGO-CLASS           PIC X(4).
           05  CANS-VESSEL-NAME           PIC X(40).
           05  CANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANS-REMARKS               PIC X(120).
           05  CANS-FILLER          PIC X(34).
