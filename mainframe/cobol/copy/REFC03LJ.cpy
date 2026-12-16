      * ==================================================================
      * COPYBOOK : REFC03LJ - GULF CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC03LJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(16).
           05  REFC-VESSEL-NAME           PIC X(40).
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-LINE-COUNT            PIC S9(9) COMP.
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-QUANTITY              PIC S9(9) COMP.
           05  REFC-STATUS-CODE           PIC X(3).
           05  REFC-CREATED-BY            PIC X(12).
           05  REFC-FILLER          PIC X(23).
