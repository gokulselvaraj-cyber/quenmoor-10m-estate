      * ==================================================================
      * COPYBOOK : INCO06LP - AMER1OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO06LP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(12).
           05  INCO-COUNTRY-CODE          PIC X(2).
           05  INCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCO-INSURED-NAME          PIC X(60).
           05  INCO-APPROVED-FLAG         PIC X.
           05  INCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-VOYAGE-REF            PIC X(16).
           05  INCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCO-BROKER-REF            PIC X(14).
           05  INCO-CONTACT-EMAIL         PIC X(80).
           05  INCO-PORT-OF-LOADING       PIC X(5).
           05  INCO-FILLER          PIC X(29).
