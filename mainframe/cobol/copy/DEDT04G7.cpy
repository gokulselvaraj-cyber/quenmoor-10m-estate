      * ==================================================================
      * COPYBOOK : DEDT04G7 - LEVANT TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT04G7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(12).
           05  DEDT-CREATED-TS            PIC X(26).
           05  DEDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDT-CREATED-BY            PIC X(12).
           05  DEDT-PRIORITY              PIC S9(9) COMP.
           05  DEDT-SETTLEMENT-DATE       PIC 9(8).
           05  DEDT-SETTLEMENT-DATE-R REDEFINES DEDT-SETTLEMENT-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-SURVEYOR-REF          PIC X(12).
           05  DEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDT-QUANTITY              PIC S9(9) COMP.
           05  DEDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDT-FILLER          PIC X(23).
