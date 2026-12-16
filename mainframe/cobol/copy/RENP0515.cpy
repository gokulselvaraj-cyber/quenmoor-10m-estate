      * ==================================================================
      * COPYBOOK : RENP0515 - EMEA1PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP0515.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(16).
           05  RENP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENP-COUNTRY-CODE          PIC X(2).
           05  RENP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENP-CREATED-TS            PIC X(26).
           05  RENP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENP-FILLER          PIC X(33).
