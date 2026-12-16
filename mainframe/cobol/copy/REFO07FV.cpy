      * ==================================================================
      * COPYBOOK : REFO07FV - IBERIA1OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO07FV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(12).
           05  REFO-APPROVED-FLAG         PIC X.
           05  REFO-CURRENCY-CODE         PIC X(3).
           05  REFO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFO-CONTACT-EMAIL         PIC X(80).
           05  REFO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFO-REMARKS               PIC X(120).
           05  REFO-PORT-OF-DISCHARGE     PIC X(5).
           05  REFO-STATUS-CODE           PIC X(3).
           05  REFO-CREATED-BY            PIC X(12).
           05  REFO-CARGO-CLASS           PIC X(4).
           05  REFO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFO-QUANTITY              PIC S9(9) COMP.
           05  REFO-FILLER          PIC X(35).
