      * ==================================================================
      * COPYBOOK : CURP02W3 - IBERIA PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP02W3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-CONTACT-EMAIL         PIC X(80).
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-PORT-OF-LOADING       PIC X(5).
           05  CURP-SURVEYOR-REF          PIC X(12).
           05  CURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-COUNTRY-CODE          PIC X(2).
           05  CURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURP-CARGO-CLASS           PIC X(4).
           05  CURP-APPROVED-FLAG         PIC X.
           05  CURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURP-FILLER          PIC X(19).
