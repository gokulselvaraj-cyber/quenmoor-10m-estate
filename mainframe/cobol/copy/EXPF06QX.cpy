      * ==================================================================
      * COPYBOOK : EXPF06QX - NORDIC1FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF06QX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(10).
           05  EXPF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPF-SURVEYOR-REF          PIC X(12).
           05  EXPF-CURRENCY-CODE         PIC X(3).
           05  EXPF-COUNTRY-CODE          PIC X(2).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-PRIORITY              PIC S9(9) COMP.
           05  EXPF-INSURED-NAME          PIC X(60).
           05  EXPF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPF-CARGO-CLASS           PIC X(4).
           05  EXPF-APPROVED-FLAG         PIC X.
           05  EXPF-EFFECTIVE-DATE        PIC 9(8).
           05  EXPF-EFFECTIVE-DATE-R REDEFINES EXPF-EFFECTIVE-DATE.
               10  EXPF-YYYY  PIC 9(4).
               10  EXPF-MM    PIC 99.
               10  EXPF-DD    PIC 99.
           05  EXPF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPF-FILLER          PIC X(25).
