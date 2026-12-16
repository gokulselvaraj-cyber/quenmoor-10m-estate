      * ==================================================================
      * COPYBOOK : INSC02VY - IBERIA CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC02VY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-INSURED-NAME          PIC X(60).
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-FILLER          PIC X(38).
