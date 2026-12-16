      * ==================================================================
      * COPYBOOK : CESF04MJ - LEVANT FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF04MJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(12).
           05  CESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESF-EFFECTIVE-DATE        PIC 9(8).
           05  CESF-EFFECTIVE-DATE-R REDEFINES CESF-EFFECTIVE-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-COUNTRY-CODE          PIC X(2).
           05  CESF-CONTACT-EMAIL         PIC X(80).
           05  CESF-EXPIRY-DATE           PIC 9(8).
           05  CESF-EXPIRY-DATE-R REDEFINES CESF-EXPIRY-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-QUANTITY              PIC S9(9) COMP.
           05  CESF-CARGO-CLASS           PIC X(4).
           05  CESF-CANCELLED-FLAG        PIC X.
           05  CESF-FILLER          PIC X(35).
