      * ==================================================================
      * COPYBOOK : ENDC01FT - APAC CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC01FT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(12).
           05  ENDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDC-CARGO-CLASS           PIC X(4).
           05  ENDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDC-COUNTRY-CODE          PIC X(2).
           05  ENDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDC-TREATY-REF            PIC X(12).
           05  ENDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDC-BROKER-REF            PIC X(14).
           05  ENDC-PERIL-CODE            PIC X(4).
           05  ENDC-FILLER          PIC X(33).
