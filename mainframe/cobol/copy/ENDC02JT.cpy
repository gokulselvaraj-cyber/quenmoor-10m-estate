      * ==================================================================
      * COPYBOOK : ENDC02JT - NORDIC CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC02JT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(16).
           05  ENDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDC-CANCELLED-FLAG        PIC X.
           05  ENDC-CONTACT-EMAIL         PIC X(80).
           05  ENDC-CARGO-CLASS           PIC X(4).
           05  ENDC-REMARKS               PIC X(120).
           05  ENDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDC-EFFECTIVE-DATE        PIC 9(8).
           05  ENDC-EFFECTIVE-DATE-R REDEFINES ENDC-EFFECTIVE-DATE.
               10  ENDC-YYYY  PIC 9(4).
               10  ENDC-MM    PIC 99.
               10  ENDC-DD    PIC 99.
           05  ENDC-FILLER          PIC X(33).
