      * ==================================================================
      * COPYBOOK : PREH06HT - AMER1HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH06HT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(10).
           05  PREH-CARGO-CLASS           PIC X(4).
           05  PREH-QUANTITY              PIC S9(9) COMP.
           05  PREH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREH-CURRENCY-CODE         PIC X(3).
           05  PREH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREH-STATUS-CODE           PIC X(3).
           05  PREH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREH-FILLER          PIC X(33).
