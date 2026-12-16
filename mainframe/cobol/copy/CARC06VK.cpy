      * ==================================================================
      * COPYBOOK : CARC06VK - NORDIC1CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC06VK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(10).
           05  CARC-LINE-COUNT            PIC S9(9) COMP.
           05  CARC-VOYAGE-REF            PIC X(16).
           05  CARC-PERIL-CODE            PIC X(4).
           05  CARC-EFFECTIVE-DATE        PIC 9(8).
           05  CARC-EFFECTIVE-DATE-R REDEFINES CARC-EFFECTIVE-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-STATUS-CODE           PIC X(3).
           05  CARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-EXPIRY-DATE           PIC 9(8).
           05  CARC-EXPIRY-DATE-R REDEFINES CARC-EXPIRY-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-BROKER-REF            PIC X(14).
           05  CARC-FILLER          PIC X(24).
