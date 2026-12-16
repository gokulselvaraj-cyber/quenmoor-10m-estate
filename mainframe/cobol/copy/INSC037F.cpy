      * ==================================================================
      * COPYBOOK : INSC037F - IBERIA CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC037F.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-REMARKS               PIC X(120).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-FILLER          PIC X(19).
