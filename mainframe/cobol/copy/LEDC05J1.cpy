      * ==================================================================
      * COPYBOOK : LEDC05J1 - EMEA1CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC05J1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(12).
           05  LEDC-CONTACT-EMAIL         PIC X(80).
           05  LEDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDC-EXPIRY-DATE           PIC 9(8).
           05  LEDC-EXPIRY-DATE-R REDEFINES LEDC-EXPIRY-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDC-REMARKS               PIC X(120).
           05  LEDC-VESSEL-NAME           PIC X(40).
           05  LEDC-APPROVED-FLAG         PIC X.
           05  LEDC-COUNTRY-CODE          PIC X(2).
           05  LEDC-CURRENCY-CODE         PIC X(3).
           05  LEDC-CARGO-CLASS           PIC X(4).
           05  LEDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDC-FILLER          PIC X(29).
