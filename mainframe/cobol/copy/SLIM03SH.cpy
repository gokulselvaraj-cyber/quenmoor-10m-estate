      * ==================================================================
      * COPYBOOK : SLIM03SH - GULF MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM03SH.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(16).
           05  SLIM-LIEN-FLAG             PIC X.
           05  SLIM-LINE-COUNT            PIC S9(9) COMP.
           05  SLIM-EXPIRY-DATE           PIC 9(8).
           05  SLIM-EXPIRY-DATE-R REDEFINES SLIM-EXPIRY-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-PRIORITY              PIC S9(9) COMP.
           05  SLIM-REMARKS               PIC X(120).
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-APPROVED-FLAG         PIC X.
           05  SLIM-COUNTRY-CODE          PIC X(2).
           05  SLIM-UPDATED-TS            PIC X(26).
           05  SLIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIM-VESSEL-NAME           PIC X(40).
           05  SLIM-FILLER          PIC X(33).
