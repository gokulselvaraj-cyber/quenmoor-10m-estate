      * ==================================================================
      * COPYBOOK : CESH083J - GULF1HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH083J.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(16).
           05  CESH-PRIORITY              PIC S9(9) COMP.
           05  CESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESH-INSURED-NAME          PIC X(60).
           05  CESH-CONTACT-EMAIL         PIC X(80).
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-COUNTRY-CODE          PIC X(2).
           05  CESH-CARGO-CLASS           PIC X(4).
           05  CESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESH-SURVEYOR-REF          PIC X(12).
           05  CESH-PORT-OF-LOADING       PIC X(5).
           05  CESH-FILLER          PIC X(23).
