      * ==================================================================
      * COPYBOOK : BORL05Z9 - APAC1LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL05Z9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(12).
           05  BORL-QUANTITY              PIC S9(9) COMP.
           05  BORL-STATUS-CODE           PIC X(3).
           05  BORL-PERIL-CODE            PIC X(4).
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-PORT-OF-LOADING       PIC X(5).
           05  BORL-VESSEL-NAME           PIC X(40).
           05  BORL-SETTLEMENT-DATE       PIC 9(8).
           05  BORL-SETTLEMENT-DATE-R REDEFINES BORL-SETTLEMENT-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-REMARKS               PIC X(120).
           05  BORL-PORT-OF-DISCHARGE     PIC X(5).
           05  BORL-CURRENCY-CODE         PIC X(3).
           05  BORL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORL-FILLER          PIC X(37).
