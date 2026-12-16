      * ==================================================================
      * COPYBOOK : INSF0343 - IBERIA FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF0343.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-VESSEL-NAME           PIC X(40).
           05  INSF-CANCELLED-FLAG        PIC X.
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-FILLER          PIC X(19).
