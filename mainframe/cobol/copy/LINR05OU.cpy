      * ==================================================================
      * COPYBOOK : LINR05OU - APAC1REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR05OU.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(10).
           05  LINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINR-COUNTRY-CODE          PIC X(2).
           05  LINR-REMARKS               PIC X(120).
           05  LINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINR-CREATED-BY            PIC X(12).
           05  LINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINR-PRIORITY              PIC S9(9) COMP.
           05  LINR-CURRENCY-CODE         PIC X(3).
           05  LINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINR-FILLER          PIC X(22).
