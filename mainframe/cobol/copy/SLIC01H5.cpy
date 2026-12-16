      * ==================================================================
      * COPYBOOK : SLIC01H5 - APAC CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC01H5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(10).
           05  SLIC-CREATED-TS            PIC X(26).
           05  SLIC-CARGO-CLASS           PIC X(4).
           05  SLIC-SURVEYOR-REF          PIC X(12).
           05  SLIC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIC-COUNTRY-CODE          PIC X(2).
           05  SLIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIC-FILLER          PIC X(33).
