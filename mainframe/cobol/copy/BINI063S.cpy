      * ==================================================================
      * COPYBOOK : BINI063S - APAC1INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI063S.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(16).
           05  BINI-SETTLEMENT-DATE       PIC 9(8).
           05  BINI-SETTLEMENT-DATE-R REDEFINES BINI-SETTLEMENT-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINI-CONTACT-EMAIL         PIC X(80).
           05  BINI-TREATY-REF            PIC X(12).
           05  BINI-LINE-COUNT            PIC S9(9) COMP.
           05  BINI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINI-CURRENCY-CODE         PIC X(3).
           05  BINI-INSURED-NAME          PIC X(60).
           05  BINI-APPROVED-FLAG         PIC X.
           05  BINI-PORT-OF-DISCHARGE     PIC X(5).
           05  BINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINI-FILLER          PIC X(32).
