      * ==================================================================
      * COPYBOOK : MANC02TZ - IBERIA CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC02TZ.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(10).
           05  MANC-STATUS-CODE           PIC X(3).
           05  MANC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-LINE-COUNT            PIC S9(9) COMP.
           05  MANC-INSURED-NAME          PIC X(60).
           05  MANC-CREATED-BY            PIC X(12).
           05  MANC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANC-CARGO-CLASS           PIC X(4).
           05  MANC-REMARKS               PIC X(120).
           05  MANC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANC-FILLER          PIC X(39).
