      * ==================================================================
      * COPYBOOK : DEDT0007 - TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT0007.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(16).
           05  DEDT-CARGO-CLASS           PIC X(4).
           05  DEDT-EFFECTIVE-DATE        PIC 9(8).
           05  DEDT-EFFECTIVE-DATE-R REDEFINES DEDT-EFFECTIVE-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDT-CREATED-BY            PIC X(12).
           05  DEDT-COUNTRY-CODE          PIC X(2).
           05  DEDT-QUANTITY              PIC S9(9) COMP.
           05  DEDT-CONTACT-EMAIL         PIC X(80).
           05  DEDT-VOYAGE-REF            PIC X(16).
           05  DEDT-CANCELLED-FLAG        PIC X.
           05  DEDT-FILLER          PIC X(23).
