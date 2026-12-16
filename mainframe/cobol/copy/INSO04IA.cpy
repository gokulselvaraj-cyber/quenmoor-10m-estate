      * ==================================================================
      * COPYBOOK : INSO04IA - LEVANT OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO04IA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-VESSEL-NAME           PIC X(40).
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-FILLER          PIC X(26).
