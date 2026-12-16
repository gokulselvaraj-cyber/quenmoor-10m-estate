      * ==================================================================
      * COPYBOOK : CURP04K3 - LEVANT PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP04K3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-STATUS-CODE           PIC X(3).
           05  CURP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-CONTACT-EMAIL         PIC X(80).
           05  CURP-SURVEYOR-REF          PIC X(12).
           05  CURP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURP-CARGO-CLASS           PIC X(4).
           05  CURP-CURRENCY-CODE         PIC X(3).
           05  CURP-FILLER          PIC X(19).
