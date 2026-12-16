      * ==================================================================
      * COPYBOOK : SLIL0035 - LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL0035.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIL-EXPIRY-DATE           PIC 9(8).
           05  SLIL-EXPIRY-DATE-R REDEFINES SLIL-EXPIRY-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-LIEN-FLAG             PIC X.
           05  SLIL-CREATED-BY            PIC X(12).
           05  SLIL-UPDATED-TS            PIC X(26).
           05  SLIL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIL-LINE-COUNT            PIC S9(9) COMP.
           05  SLIL-INSURED-NAME          PIC X(60).
           05  SLIL-EFFECTIVE-DATE        PIC 9(8).
           05  SLIL-EFFECTIVE-DATE-R REDEFINES SLIL-EFFECTIVE-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-FILLER          PIC X(33).
