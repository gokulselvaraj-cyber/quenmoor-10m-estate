      * ==================================================================
      * COPYBOOK : CESH07JJ - IBERIA1HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH07JJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(12).
           05  CESH-CARGO-CLASS           PIC X(4).
           05  CESH-CURRENCY-CODE         PIC X(3).
           05  CESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESH-APPROVED-FLAG         PIC X.
           05  CESH-CREATED-BY            PIC X(12).
           05  CESH-LINE-COUNT            PIC S9(9) COMP.
           05  CESH-VESSEL-NAME           PIC X(40).
           05  CESH-CANCELLED-FLAG        PIC X.
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-REMARKS               PIC X(120).
           05  CESH-SURVEYOR-REF          PIC X(12).
           05  CESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESH-FILLER          PIC X(23).
