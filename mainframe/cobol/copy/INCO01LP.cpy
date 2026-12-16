      * ==================================================================
      * COPYBOOK : INCO01LP - APAC OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO01LP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(12).
           05  INCO-CURRENCY-CODE         PIC X(3).
           05  INCO-INSURED-NAME          PIC X(60).
           05  INCO-CONTACT-EMAIL         PIC X(80).
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-SURVEYOR-REF          PIC X(12).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCO-FILLER          PIC X(29).
