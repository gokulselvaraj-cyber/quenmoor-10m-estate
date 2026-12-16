      * ==================================================================
      * COPYBOOK : CONM07ZM - GULF1MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM07ZM.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(10).
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-LINE-COUNT            PIC S9(9) COMP.
           05  CONM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONM-CONTACT-EMAIL         PIC X(80).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-REMARKS               PIC X(120).
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONM-SETTLEMENT-DATE       PIC 9(8).
           05  CONM-SETTLEMENT-DATE-R REDEFINES CONM-SETTLEMENT-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-TREATY-REF            PIC X(12).
           05  CONM-FILLER          PIC X(26).
