      * ==================================================================
      * COPYBOOK : VOYP04OO - LEVANT PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP04OO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(10).
           05  VOYP-INSURED-NAME          PIC X(60).
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-VESSEL-NAME           PIC X(40).
           05  VOYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYP-APPROVED-FLAG         PIC X.
           05  VOYP-REMARKS               PIC X(120).
           05  VOYP-EFFECTIVE-DATE        PIC 9(8).
           05  VOYP-EFFECTIVE-DATE-R REDEFINES VOYP-EFFECTIVE-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-CARGO-CLASS           PIC X(4).
           05  VOYP-CREATED-TS            PIC X(26).
           05  VOYP-FILLER          PIC X(16).
