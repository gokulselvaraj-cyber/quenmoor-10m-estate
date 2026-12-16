      * ==================================================================
      * COPYBOOK : TRET07QK - IBERIA1TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET07QK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(16).
           05  TRET-LINE-COUNT            PIC S9(9) COMP.
           05  TRET-EFFECTIVE-DATE        PIC 9(8).
           05  TRET-EFFECTIVE-DATE-R REDEFINES TRET-EFFECTIVE-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-CURRENCY-CODE         PIC X(3).
           05  TRET-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRET-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRET-BROKER-REF            PIC X(14).
           05  TRET-LIEN-FLAG             PIC X.
           05  TRET-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRET-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRET-SETTLEMENT-DATE       PIC 9(8).
           05  TRET-SETTLEMENT-DATE-R REDEFINES TRET-SETTLEMENT-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-FILLER          PIC X(36).
