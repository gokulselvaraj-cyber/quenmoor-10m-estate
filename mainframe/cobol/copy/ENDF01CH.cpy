      * ==================================================================
      * COPYBOOK : ENDF01CH - APAC FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF01CH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(16).
           05  ENDF-CREATED-BY            PIC X(12).
           05  ENDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDF-INSURED-NAME          PIC X(60).
           05  ENDF-EXPIRY-DATE           PIC 9(8).
           05  ENDF-EXPIRY-DATE-R REDEFINES ENDF-EXPIRY-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-CARGO-CLASS           PIC X(4).
           05  ENDF-CONTACT-EMAIL         PIC X(80).
           05  ENDF-CURRENCY-CODE         PIC X(3).
           05  ENDF-FILLER          PIC X(33).
