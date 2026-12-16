      * ==================================================================
      * COPYBOOK : ENDC05VT - APAC1CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC05VT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(16).
           05  ENDC-VOYAGE-REF            PIC X(16).
           05  ENDC-UPDATED-TS            PIC X(26).
           05  ENDC-COUNTRY-CODE          PIC X(2).
           05  ENDC-CREATED-TS            PIC X(26).
           05  ENDC-PRIORITY              PIC S9(9) COMP.
           05  ENDC-SETTLEMENT-DATE       PIC 9(8).
           05  ENDC-SETTLEMENT-DATE-R REDEFINES ENDC-SETTLEMENT-DATE.
               10  ENDC-YYYY  PIC 9(4).
               10  ENDC-MM    PIC 99.
               10  ENDC-DD    PIC 99.
           05  ENDC-PERIL-CODE            PIC X(4).
           05  ENDC-CARGO-CLASS           PIC X(4).
           05  ENDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-INSURED-NAME          PIC X(60).
           05  ENDC-CREATED-BY            PIC X(12).
           05  ENDC-FILLER          PIC X(33).
