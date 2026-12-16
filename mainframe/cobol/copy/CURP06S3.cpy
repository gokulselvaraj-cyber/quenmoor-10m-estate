      * ==================================================================
      * COPYBOOK : CURP06S3 - NORDIC1PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP06S3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(10).
           05  CURP-EFFECTIVE-DATE        PIC 9(8).
           05  CURP-EFFECTIVE-DATE-R REDEFINES CURP-EFFECTIVE-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-PORT-OF-LOADING       PIC X(5).
           05  CURP-SURVEYOR-REF          PIC X(12).
           05  CURP-LIEN-FLAG             PIC X.
           05  CURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-FILLER          PIC X(19).
