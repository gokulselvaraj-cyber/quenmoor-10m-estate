      * ==================================================================
      * COPYBOOK : REFC01XJ - AMER CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC01XJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(12).
           05  REFC-REMARKS               PIC X(120).
           05  REFC-LIEN-FLAG             PIC X.
           05  REFC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFC-STATUS-CODE           PIC X(3).
           05  REFC-VOYAGE-REF            PIC X(16).
           05  REFC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFC-TREATY-REF            PIC X(12).
           05  REFC-CARGO-CLASS           PIC X(4).
           05  REFC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFC-COUNTRY-CODE          PIC X(2).
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-FILLER          PIC X(23).
