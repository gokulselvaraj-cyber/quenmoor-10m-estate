      * ==================================================================
      * COPYBOOK : ROUI07E0 - IBERIA1INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI07E0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(12).
           05  ROUI-TREATY-REF            PIC X(12).
           05  ROUI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUI-EFFECTIVE-DATE        PIC 9(8).
           05  ROUI-EFFECTIVE-DATE-R REDEFINES ROUI-EFFECTIVE-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-SETTLEMENT-DATE       PIC 9(8).
           05  ROUI-SETTLEMENT-DATE-R REDEFINES ROUI-SETTLEMENT-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUI-STATUS-CODE           PIC X(3).
           05  ROUI-CARGO-CLASS           PIC X(4).
           05  ROUI-FILLER          PIC X(16).
