      * ==================================================================
      * COPYBOOK : VOYP03KO - GULF PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP03KO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(12).
           05  VOYP-CREATED-TS            PIC X(26).
           05  VOYP-SETTLEMENT-DATE       PIC 9(8).
           05  VOYP-SETTLEMENT-DATE-R REDEFINES VOYP-SETTLEMENT-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-CARGO-CLASS           PIC X(4).
           05  VOYP-PERIL-CODE            PIC X(4).
           05  VOYP-INSURED-NAME          PIC X(60).
           05  VOYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYP-REMARKS               PIC X(120).
           05  VOYP-FILLER          PIC X(16).
