      * ==================================================================
      * COPYBOOK : BINM05I4 - EMEA1MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM05I4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(12).
           05  BINM-PORT-OF-DISCHARGE     PIC X(5).
           05  BINM-SETTLEMENT-DATE       PIC 9(8).
           05  BINM-SETTLEMENT-DATE-R REDEFINES BINM-SETTLEMENT-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-PORT-OF-LOADING       PIC X(5).
           05  BINM-EFFECTIVE-DATE        PIC 9(8).
           05  BINM-EFFECTIVE-DATE-R REDEFINES BINM-EFFECTIVE-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-VESSEL-NAME           PIC X(40).
           05  BINM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINM-TREATY-REF            PIC X(12).
           05  BINM-PERIL-CODE            PIC X(4).
           05  BINM-CREATED-TS            PIC X(26).
           05  BINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINM-FILLER          PIC X(20).
