      * ==================================================================
      * COPYBOOK : CURI04GR - LEVANT INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI04GR.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-LINE-COUNT            PIC S9(9) COMP.
           05  CURI-QUANTITY              PIC S9(9) COMP.
           05  CURI-CURRENCY-CODE         PIC X(3).
           05  CURI-SETTLEMENT-DATE       PIC 9(8).
           05  CURI-SETTLEMENT-DATE-R REDEFINES CURI-SETTLEMENT-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-VOYAGE-REF            PIC X(16).
           05  CURI-PERIL-CODE            PIC X(4).
           05  CURI-CARGO-CLASS           PIC X(4).
           05  CURI-PRIORITY              PIC S9(9) COMP.
           05  CURI-EXPIRY-DATE           PIC 9(8).
           05  CURI-EXPIRY-DATE-R REDEFINES CURI-EXPIRY-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-STATUS-CODE           PIC X(3).
           05  CURI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURI-FILLER          PIC X(19).
