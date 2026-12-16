      * ==================================================================
      * COPYBOOK : SLIS01NT - APAC STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS01NT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(16).
           05  SLIS-LINE-COUNT            PIC S9(9) COMP.
           05  SLIS-EXPIRY-DATE           PIC 9(8).
           05  SLIS-EXPIRY-DATE-R REDEFINES SLIS-EXPIRY-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-QUANTITY              PIC S9(9) COMP.
           05  SLIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIS-COUNTRY-CODE          PIC X(2).
           05  SLIS-SETTLEMENT-DATE       PIC 9(8).
           05  SLIS-SETTLEMENT-DATE-R REDEFINES SLIS-SETTLEMENT-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-UPDATED-TS            PIC X(26).
           05  SLIS-FILLER          PIC X(33).
