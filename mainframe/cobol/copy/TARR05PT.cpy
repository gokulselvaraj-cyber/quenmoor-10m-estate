      * ==================================================================
      * COPYBOOK : TARR05PT - APAC1REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR05PT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(12).
           05  TARR-PRIORITY              PIC S9(9) COMP.
           05  TARR-REMARKS               PIC X(120).
           05  TARR-CONTACT-EMAIL         PIC X(80).
           05  TARR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARR-BROKER-REF            PIC X(14).
           05  TARR-CURRENCY-CODE         PIC X(3).
           05  TARR-INSURED-NAME          PIC X(60).
           05  TARR-FILLER          PIC X(33).
