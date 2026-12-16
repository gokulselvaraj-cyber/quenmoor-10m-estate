      * ==================================================================
      * COPYBOOK : COMR07BU - IBERIA1REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR07BU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(10).
           05  COMR-EFFECTIVE-DATE        PIC 9(8).
           05  COMR-EFFECTIVE-DATE-R REDEFINES COMR-EFFECTIVE-DATE.
               10  COMR-YYYY  PIC 9(4).
               10  COMR-MM    PIC 99.
               10  COMR-DD    PIC 99.
           05  COMR-SETTLEMENT-DATE       PIC 9(8).
           05  COMR-SETTLEMENT-DATE-R REDEFINES COMR-SETTLEMENT-DATE.
               10  COMR-YYYY  PIC 9(4).
               10  COMR-MM    PIC 99.
               10  COMR-DD    PIC 99.
           05  COMR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMR-CONTACT-EMAIL         PIC X(80).
           05  COMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMR-CURRENCY-CODE         PIC X(3).
           05  COMR-CARGO-CLASS           PIC X(4).
           05  COMR-FILLER          PIC X(34).
