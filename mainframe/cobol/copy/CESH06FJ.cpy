      * ==================================================================
      * COPYBOOK : CESH06FJ - AMER1HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH06FJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(12).
           05  CESH-BROKER-REF            PIC X(14).
           05  CESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESH-CONTACT-EMAIL         PIC X(80).
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-QUANTITY              PIC S9(9) COMP.
           05  CESH-LIEN-FLAG             PIC X.
           05  CESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESH-CURRENCY-CODE         PIC X(3).
           05  CESH-FILLER          PIC X(23).
