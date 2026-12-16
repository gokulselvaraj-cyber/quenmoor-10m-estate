      * ==================================================================
      * COPYBOOK : INCO089P - GULF1OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO089P.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(16).
           05  INCO-LINE-COUNT            PIC S9(9) COMP.
           05  INCO-CONTACT-EMAIL         PIC X(80).
           05  INCO-COUNTRY-CODE          PIC X(2).
           05  INCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCO-APPROVED-FLAG         PIC X.
           05  INCO-PORT-OF-DISCHARGE     PIC X(5).
           05  INCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCO-BROKER-REF            PIC X(14).
           05  INCO-CANCELLED-FLAG        PIC X.
           05  INCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCO-FILLER          PIC X(29).
