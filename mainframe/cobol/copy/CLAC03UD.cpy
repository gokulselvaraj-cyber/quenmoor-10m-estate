      * ==================================================================
      * COPYBOOK : CLAC03UD - GULF CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC03UD.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-BROKER-REF            PIC X(14).
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-SETTLEMENT-DATE       PIC 9(8).
           05  CLAC-SETTLEMENT-DATE-R REDEFINES CLAC-SETTLEMENT-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-PORT-OF-LOADING       PIC X(5).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAC-CREATED-TS            PIC X(26).
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-FILLER          PIC X(29).
