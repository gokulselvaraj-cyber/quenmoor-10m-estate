      * ==================================================================
      * COPYBOOK : BORS05BX - EMEA1STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS05BX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(12).
           05  BORS-EXPIRY-DATE           PIC 9(8).
           05  BORS-EXPIRY-DATE-R REDEFINES BORS-EXPIRY-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-PERIL-CODE            PIC X(4).
           05  BORS-CREATED-BY            PIC X(12).
           05  BORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-CREATED-TS            PIC X(26).
           05  BORS-SURVEYOR-REF          PIC X(12).
           05  BORS-VOYAGE-REF            PIC X(16).
           05  BORS-CANCELLED-FLAG        PIC X.
           05  BORS-SETTLEMENT-DATE       PIC 9(8).
           05  BORS-SETTLEMENT-DATE-R REDEFINES BORS-SETTLEMENT-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-PRIORITY              PIC S9(9) COMP.
           05  BORS-FILLER          PIC X(37).
