      * ==================================================================
      * COPYBOOK : CARO041W - BALTIC OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO041W.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(16).
           05  CARO-INSURED-NAME          PIC X(60).
           05  CARO-EFFECTIVE-DATE        PIC 9(8).
           05  CARO-EFFECTIVE-DATE-R REDEFINES CARO-EFFECTIVE-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-PRIORITY              PIC S9(9) COMP.
           05  CARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARO-FILLER          PIC X(36).
