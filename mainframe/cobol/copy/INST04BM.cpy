      * ==================================================================
      * COPYBOOK : INST04BM - BALTIC TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST04BM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-UPDATED-TS            PIC X(26).
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-INSURED-NAME          PIC X(60).
           05  INST-QUANTITY              PIC S9(9) COMP.
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(26).
