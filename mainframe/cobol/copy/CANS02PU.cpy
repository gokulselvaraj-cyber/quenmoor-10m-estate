      * ==================================================================
      * COPYBOOK : CANS02PU - NORDIC STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS02PU.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(12).
           05  CANS-EXPIRY-DATE           PIC 9(8).
           05  CANS-EXPIRY-DATE-R REDEFINES CANS-EXPIRY-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANS-UPDATED-TS            PIC X(26).
           05  CANS-CONTACT-EMAIL         PIC X(80).
           05  CANS-QUANTITY              PIC S9(9) COMP.
           05  CANS-BROKER-REF            PIC X(14).
           05  CANS-REMARKS               PIC X(120).
           05  CANS-VESSEL-NAME           PIC X(40).
           05  CANS-SETTLEMENT-DATE       PIC 9(8).
           05  CANS-SETTLEMENT-DATE-R REDEFINES CANS-SETTLEMENT-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-CREATED-TS            PIC X(26).
           05  CANS-FILLER          PIC X(34).
