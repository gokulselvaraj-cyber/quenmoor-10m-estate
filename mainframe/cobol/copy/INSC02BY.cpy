      * ==================================================================
      * COPYBOOK : INSC02BY - NORDIC CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC02BY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-FILLER          PIC X(38).
