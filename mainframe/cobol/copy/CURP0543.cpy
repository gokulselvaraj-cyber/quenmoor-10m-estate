      * ==================================================================
      * COPYBOOK : CURP0543 - EMEA1PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP0543.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURP-STATUS-CODE           PIC X(3).
           05  CURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURP-VOYAGE-REF            PIC X(16).
           05  CURP-REMARKS               PIC X(120).
           05  CURP-PORT-OF-LOADING       PIC X(5).
           05  CURP-PERIL-CODE            PIC X(4).
           05  CURP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURP-QUANTITY              PIC S9(9) COMP.
           05  CURP-SETTLEMENT-DATE       PIC 9(8).
           05  CURP-SETTLEMENT-DATE-R REDEFINES CURP-SETTLEMENT-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-CONTACT-EMAIL         PIC X(80).
           05  CURP-FILLER          PIC X(19).
