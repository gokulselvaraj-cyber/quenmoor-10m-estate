      * ==================================================================
      * COPYBOOK : CESH00VJ - EMEA HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH00VJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(10).
           05  CESH-CURRENCY-CODE         PIC X(3).
           05  CESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESH-BROKER-REF            PIC X(14).
           05  CESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESH-TREATY-REF            PIC X(12).
           05  CESH-FILLER          PIC X(23).
