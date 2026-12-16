      * ==================================================================
      * COPYBOOK : ENDC00VT - EMEA CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC00VT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(16).
           05  ENDC-CURRENCY-CODE         PIC X(3).
           05  ENDC-CONTACT-EMAIL         PIC X(80).
           05  ENDC-EXPIRY-DATE           PIC 9(8).
           05  ENDC-EXPIRY-DATE-R REDEFINES ENDC-EXPIRY-DATE.
               10  ENDC-YYYY  PIC 9(4).
               10  ENDC-MM    PIC 99.
               10  ENDC-DD    PIC 99.
           05  ENDC-BROKER-REF            PIC X(14).
           05  ENDC-VESSEL-NAME           PIC X(40).
           05  ENDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDC-INSURED-NAME          PIC X(60).
           05  ENDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDC-CREATED-BY            PIC X(12).
           05  ENDC-FILLER          PIC X(33).
