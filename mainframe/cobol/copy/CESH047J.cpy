      * ==================================================================
      * COPYBOOK : CESH047J - BALTIC HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH047J.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(16).
           05  CESH-STATUS-CODE           PIC X(3).
           05  CESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESH-INSURED-NAME          PIC X(60).
           05  CESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESH-CANCELLED-FLAG        PIC X.
           05  CESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESH-VOYAGE-REF            PIC X(16).
           05  CESH-PORT-OF-LOADING       PIC X(5).
           05  CESH-FILLER          PIC X(23).
