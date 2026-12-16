      * ==================================================================
      * COPYBOOK : CURP03G3 - GULF PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP03G3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-VOYAGE-REF            PIC X(16).
           05  CURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURP-CONTACT-EMAIL         PIC X(80).
           05  CURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-EFFECTIVE-DATE        PIC 9(8).
           05  CURP-EFFECTIVE-DATE-R REDEFINES CURP-EFFECTIVE-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-COUNTRY-CODE          PIC X(2).
           05  CURP-SURVEYOR-REF          PIC X(12).
           05  CURP-FILLER          PIC X(19).
