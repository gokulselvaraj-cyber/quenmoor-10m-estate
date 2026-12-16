      * ==================================================================
      * COPYBOOK : CESH05BJ - EMEA1HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH05BJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(16).
           05  CESH-SETTLEMENT-DATE       PIC 9(8).
           05  CESH-SETTLEMENT-DATE-R REDEFINES CESH-SETTLEMENT-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESH-CONTACT-EMAIL         PIC X(80).
           05  CESH-VESSEL-NAME           PIC X(40).
           05  CESH-REMARKS               PIC X(120).
           05  CESH-PORT-OF-DISCHARGE     PIC X(5).
           05  CESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESH-PORT-OF-LOADING       PIC X(5).
           05  CESH-CREATED-BY            PIC X(12).
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-FILLER          PIC X(23).
