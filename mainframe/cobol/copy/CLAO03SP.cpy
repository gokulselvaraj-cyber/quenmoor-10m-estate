      * ==================================================================
      * COPYBOOK : CLAO03SP - GULF OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO03SP.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-SETTLEMENT-DATE       PIC 9(8).
           05  CLAO-SETTLEMENT-DATE-R REDEFINES CLAO-SETTLEMENT-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-PORT-OF-LOADING       PIC X(5).
           05  CLAO-EFFECTIVE-DATE        PIC 9(8).
           05  CLAO-EFFECTIVE-DATE-R REDEFINES CLAO-EFFECTIVE-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-EXPIRY-DATE           PIC 9(8).
           05  CLAO-EXPIRY-DATE-R REDEFINES CLAO-EXPIRY-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-CREATED-TS            PIC X(26).
           05  CLAO-FILLER          PIC X(17).
