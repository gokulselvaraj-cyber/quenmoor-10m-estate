      * ==================================================================
      * COPYBOOK : BORL07N9 - IBERIA1LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL07N9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(10).
           05  BORL-VESSEL-NAME           PIC X(40).
           05  BORL-SETTLEMENT-DATE       PIC 9(8).
           05  BORL-SETTLEMENT-DATE-R REDEFINES BORL-SETTLEMENT-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORL-PORT-OF-LOADING       PIC X(5).
           05  BORL-EFFECTIVE-DATE        PIC 9(8).
           05  BORL-EFFECTIVE-DATE-R REDEFINES BORL-EFFECTIVE-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-LIEN-FLAG             PIC X.
           05  BORL-TREATY-REF            PIC X(12).
           05  BORL-CURRENCY-CODE         PIC X(3).
           05  BORL-INSURED-NAME          PIC X(60).
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-FILLER          PIC X(37).
