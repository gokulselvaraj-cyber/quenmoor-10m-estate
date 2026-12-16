      * ==================================================================
      * COPYBOOK : EXPM06XL - NORDIC1MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM06XL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(12).
           05  EXPM-INSURED-NAME          PIC X(60).
           05  EXPM-VESSEL-NAME           PIC X(40).
           05  EXPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPM-CARGO-CLASS           PIC X(4).
           05  EXPM-PRIORITY              PIC S9(9) COMP.
           05  EXPM-STATUS-CODE           PIC X(3).
           05  EXPM-COUNTRY-CODE          PIC X(2).
           05  EXPM-EXPIRY-DATE           PIC 9(8).
           05  EXPM-EXPIRY-DATE-R REDEFINES EXPM-EXPIRY-DATE.
               10  EXPM-YYYY  PIC 9(4).
               10  EXPM-MM    PIC 99.
               10  EXPM-DD    PIC 99.
           05  EXPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPM-CREATED-TS            PIC X(26).
           05  EXPM-CANCELLED-FLAG        PIC X.
           05  EXPM-CONTACT-EMAIL         PIC X(80).
           05  EXPM-FILLER          PIC X(25).
