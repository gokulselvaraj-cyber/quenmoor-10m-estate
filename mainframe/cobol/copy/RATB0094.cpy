      * ==================================================================
      * COPYBOOK : RATB0094 - BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB0094.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(16).
           05  RATB-SURVEYOR-REF          PIC X(12).
           05  RATB-CANCELLED-FLAG        PIC X.
           05  RATB-UPDATED-TS            PIC X(26).
           05  RATB-LINE-COUNT            PIC S9(9) COMP.
           05  RATB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATB-EFFECTIVE-DATE        PIC 9(8).
           05  RATB-EFFECTIVE-DATE-R REDEFINES RATB-EFFECTIVE-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-CREATED-BY            PIC X(12).
           05  RATB-COUNTRY-CODE          PIC X(2).
           05  RATB-PORT-OF-DISCHARGE     PIC X(5).
           05  RATB-CARGO-CLASS           PIC X(4).
           05  RATB-TREATY-REF            PIC X(12).
           05  RATB-FILLER          PIC X(32).
