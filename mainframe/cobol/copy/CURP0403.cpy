      * ==================================================================
      * COPYBOOK : CURP0403 - BALTIC PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP0403.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURP-REMARKS               PIC X(120).
           05  CURP-LIEN-FLAG             PIC X.
           05  CURP-PRIORITY              PIC S9(9) COMP.
           05  CURP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURP-PORT-OF-LOADING       PIC X(5).
           05  CURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURP-FILLER          PIC X(19).
