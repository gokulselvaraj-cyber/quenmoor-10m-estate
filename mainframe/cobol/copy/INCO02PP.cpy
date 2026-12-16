      * ==================================================================
      * COPYBOOK : INCO02PP - NORDIC OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO02PP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(10).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCO-CONTACT-EMAIL         PIC X(80).
           05  INCO-VOYAGE-REF            PIC X(16).
           05  INCO-COUNTRY-CODE          PIC X(2).
           05  INCO-CARGO-CLASS           PIC X(4).
           05  INCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCO-CURRENCY-CODE         PIC X(3).
           05  INCO-FILLER          PIC X(29).
