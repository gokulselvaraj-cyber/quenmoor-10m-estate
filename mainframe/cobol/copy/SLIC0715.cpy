      * ==================================================================
      * COPYBOOK : SLIC0715 - NORDIC1CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC0715.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(16).
           05  SLIC-INSURED-NAME          PIC X(60).
           05  SLIC-SETTLEMENT-DATE       PIC 9(8).
           05  SLIC-SETTLEMENT-DATE-R REDEFINES SLIC-SETTLEMENT-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIC-LIEN-FLAG             PIC X.
           05  SLIC-APPROVED-FLAG         PIC X.
           05  SLIC-REMARKS               PIC X(120).
           05  SLIC-CURRENCY-CODE         PIC X(3).
           05  SLIC-SURVEYOR-REF          PIC X(12).
           05  SLIC-FILLER          PIC X(33).
