      * ==================================================================
      * COPYBOOK : LINC00BI - CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC00BI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(10).
           05  LINC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-QUANTITY              PIC S9(9) COMP.
           05  LINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINC-CREATED-BY            PIC X(12).
           05  LINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-TREATY-REF            PIC X(12).
           05  LINC-REMARKS               PIC X(120).
           05  LINC-SETTLEMENT-DATE       PIC 9(8).
           05  LINC-SETTLEMENT-DATE-R REDEFINES LINC-SETTLEMENT-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-FILLER          PIC X(22).
