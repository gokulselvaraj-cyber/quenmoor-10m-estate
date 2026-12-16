      * ==================================================================
      * COPYBOOK : CONC00OA - EMEA CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC00OA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-REMARKS               PIC X(120).
           05  CONC-VOYAGE-REF            PIC X(16).
           05  CONC-BROKER-REF            PIC X(14).
           05  CONC-EXPIRY-DATE           PIC 9(8).
           05  CONC-EXPIRY-DATE-R REDEFINES CONC-EXPIRY-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONC-VESSEL-NAME           PIC X(40).
           05  CONC-QUANTITY              PIC S9(9) COMP.
           05  CONC-FILLER          PIC X(26).
