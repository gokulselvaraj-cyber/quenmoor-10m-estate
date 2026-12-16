      * ==================================================================
      * COPYBOOK : CONI00QC - EMEA INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI00QC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(16).
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-SETTLEMENT-DATE       PIC 9(8).
           05  CONI-SETTLEMENT-DATE-R REDEFINES CONI-SETTLEMENT-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-INSURED-NAME          PIC X(60).
           05  CONI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-CURRENCY-CODE         PIC X(3).
           05  CONI-EXPIRY-DATE           PIC 9(8).
           05  CONI-EXPIRY-DATE-R REDEFINES CONI-EXPIRY-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-APPROVED-FLAG         PIC X.
           05  CONI-FILLER          PIC X(28).
