      * ==================================================================
      * COPYBOOK : ENDC07JT - IBERIA1CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC07JT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(12).
           05  ENDC-CANCELLED-FLAG        PIC X.
           05  ENDC-BROKER-REF            PIC X(14).
           05  ENDC-VESSEL-NAME           PIC X(40).
           05  ENDC-QUANTITY              PIC S9(9) COMP.
           05  ENDC-CREATED-TS            PIC X(26).
           05  ENDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDC-EFFECTIVE-DATE        PIC 9(8).
           05  ENDC-EFFECTIVE-DATE-R REDEFINES ENDC-EFFECTIVE-DATE.
               10  ENDC-YYYY  PIC 9(4).
               10  ENDC-MM    PIC 99.
               10  ENDC-DD    PIC 99.
           05  ENDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDC-PRIORITY              PIC S9(9) COMP.
           05  ENDC-CREATED-BY            PIC X(12).
           05  ENDC-COUNTRY-CODE          PIC X(2).
           05  ENDC-FILLER          PIC X(33).
