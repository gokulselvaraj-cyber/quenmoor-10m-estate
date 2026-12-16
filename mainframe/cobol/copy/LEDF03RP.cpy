      * ==================================================================
      * COPYBOOK : LEDF03RP - GULF FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF03RP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(16).
           05  LEDF-EFFECTIVE-DATE        PIC 9(8).
           05  LEDF-EFFECTIVE-DATE-R REDEFINES LEDF-EFFECTIVE-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-TREATY-REF            PIC X(12).
           05  LEDF-PERIL-CODE            PIC X(4).
           05  LEDF-CREATED-TS            PIC X(26).
           05  LEDF-SURVEYOR-REF          PIC X(12).
           05  LEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDF-BROKER-REF            PIC X(14).
           05  LEDF-REMARKS               PIC X(120).
           05  LEDF-COUNTRY-CODE          PIC X(2).
           05  LEDF-LINE-COUNT            PIC S9(9) COMP.
           05  LEDF-FILLER          PIC X(29).
