      * ==================================================================
      * COPYBOOK : LINT0536 - EMEA1TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT0536.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(12).
           05  LINT-BROKER-REF            PIC X(14).
           05  LINT-QUANTITY              PIC S9(9) COMP.
           05  LINT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINT-PORT-OF-DISCHARGE     PIC X(5).
           05  LINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINT-PERIL-CODE            PIC X(4).
           05  LINT-SETTLEMENT-DATE       PIC 9(8).
           05  LINT-SETTLEMENT-DATE-R REDEFINES LINT-SETTLEMENT-DATE.
               10  LINT-YYYY  PIC 9(4).
               10  LINT-MM    PIC 99.
               10  LINT-DD    PIC 99.
           05  LINT-LIEN-FLAG             PIC X.
           05  LINT-CURRENCY-CODE         PIC X(3).
           05  LINT-STATUS-CODE           PIC X(3).
           05  LINT-INSURED-NAME          PIC X(60).
           05  LINT-LINE-COUNT            PIC S9(9) COMP.
           05  LINT-FILLER          PIC X(34).
