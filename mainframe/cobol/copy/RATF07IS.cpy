      * ==================================================================
      * COPYBOOK : RATF07IS - IBERIA1FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF07IS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(10).
           05  RATF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATF-EFFECTIVE-DATE        PIC 9(8).
           05  RATF-EFFECTIVE-DATE-R REDEFINES RATF-EFFECTIVE-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-INSURED-NAME          PIC X(60).
           05  RATF-PORT-OF-DISCHARGE     PIC X(5).
           05  RATF-CREATED-BY            PIC X(12).
           05  RATF-CONTACT-EMAIL         PIC X(80).
           05  RATF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATF-REMARKS               PIC X(120).
           05  RATF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATF-CARGO-CLASS           PIC X(4).
           05  RATF-FILLER          PIC X(20).
