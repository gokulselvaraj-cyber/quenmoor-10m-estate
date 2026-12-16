      * ==================================================================
      * COPYBOOK : JOUI02UE - IBERIA INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI02UE.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(10).
           05  JOUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUI-CURRENCY-CODE         PIC X(3).
           05  JOUI-CARGO-CLASS           PIC X(4).
           05  JOUI-STATUS-CODE           PIC X(3).
           05  JOUI-SETTLEMENT-DATE       PIC 9(8).
           05  JOUI-SETTLEMENT-DATE-R REDEFINES JOUI-SETTLEMENT-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-PORT-OF-LOADING       PIC X(5).
           05  JOUI-BROKER-REF            PIC X(14).
           05  JOUI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUI-INSURED-NAME          PIC X(60).
           05  JOUI-FILLER          PIC X(30).
