      * ==================================================================
      * COPYBOOK : CURP07W3 - GULF1PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP07W3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(12).
           05  CURP-APPROVED-FLAG         PIC X.
           05  CURP-EXPIRY-DATE           PIC 9(8).
           05  CURP-EXPIRY-DATE-R REDEFINES CURP-EXPIRY-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-INSURED-NAME          PIC X(60).
           05  CURP-TREATY-REF            PIC X(12).
           05  CURP-LINE-COUNT            PIC S9(9) COMP.
           05  CURP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURP-BROKER-REF            PIC X(14).
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-EFFECTIVE-DATE        PIC 9(8).
           05  CURP-EFFECTIVE-DATE-R REDEFINES CURP-EFFECTIVE-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-FILLER          PIC X(19).
