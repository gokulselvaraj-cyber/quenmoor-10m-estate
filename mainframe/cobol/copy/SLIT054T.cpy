      * ==================================================================
      * COPYBOOK : SLIT054T - EMEA1TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT054T.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-CURRENCY-CODE         PIC X(3).
           05  SLIT-PORT-OF-LOADING       PIC X(5).
           05  SLIT-CARGO-CLASS           PIC X(4).
           05  SLIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIT-APPROVED-FLAG         PIC X.
           05  SLIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-REMARKS               PIC X(120).
           05  SLIT-VESSEL-NAME           PIC X(40).
           05  SLIT-SETTLEMENT-DATE       PIC 9(8).
           05  SLIT-SETTLEMENT-DATE-R REDEFINES SLIT-SETTLEMENT-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-FILLER          PIC X(21).
