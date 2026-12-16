      * ==================================================================
      * COPYBOOK : CURC07NR - IBERIA1CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC07NR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(10).
           05  CURC-QUANTITY              PIC S9(9) COMP.
           05  CURC-CARGO-CLASS           PIC X(4).
           05  CURC-REMARKS               PIC X(120).
           05  CURC-PERIL-CODE            PIC X(4).
           05  CURC-COUNTRY-CODE          PIC X(2).
           05  CURC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-STATUS-CODE           PIC X(3).
           05  CURC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURC-VOYAGE-REF            PIC X(16).
           05  CURC-VESSEL-NAME           PIC X(40).
           05  CURC-EXPIRY-DATE           PIC 9(8).
           05  CURC-EXPIRY-DATE-R REDEFINES CURC-EXPIRY-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-FILLER          PIC X(31).
