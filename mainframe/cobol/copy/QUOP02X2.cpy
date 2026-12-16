      * ==================================================================
      * COPYBOOK : QUOP02X2 - IBERIA PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP02X2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(16).
           05  QUOP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOP-LINE-COUNT            PIC S9(9) COMP.
           05  QUOP-QUANTITY              PIC S9(9) COMP.
           05  QUOP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOP-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-COUNTRY-CODE          PIC X(2).
           05  QUOP-PORT-OF-LOADING       PIC X(5).
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-REMARKS               PIC X(120).
           05  QUOP-FILLER          PIC X(30).
