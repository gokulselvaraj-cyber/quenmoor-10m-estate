      * ==================================================================
      * COPYBOOK : LEDO061D - APAC1OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO061D.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(12).
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-PRIORITY              PIC S9(9) COMP.
           05  LEDO-CONTACT-EMAIL         PIC X(80).
           05  LEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDO-CANCELLED-FLAG        PIC X.
           05  LEDO-BROKER-REF            PIC X(14).
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-APPROVED-FLAG         PIC X.
           05  LEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDO-INSURED-NAME          PIC X(60).
           05  LEDO-QUANTITY              PIC S9(9) COMP.
           05  LEDO-COUNTRY-CODE          PIC X(2).
           05  LEDO-FILLER          PIC X(17).
