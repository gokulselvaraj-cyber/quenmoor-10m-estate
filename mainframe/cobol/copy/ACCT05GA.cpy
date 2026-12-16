      * ==================================================================
      * COPYBOOK : ACCT05GA - EMEA1TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT05GA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-VOYAGE-REF            PIC X(16).
           05  ACCT-COUNTRY-CODE          PIC X(2).
           05  ACCT-EXPIRY-DATE           PIC 9(8).
           05  ACCT-EXPIRY-DATE-R REDEFINES ACCT-EXPIRY-DATE.
               10  ACCT-YYYY  PIC 9(4).
               10  ACCT-MM    PIC 99.
               10  ACCT-DD    PIC 99.
           05  ACCT-CARGO-CLASS           PIC X(4).
           05  ACCT-CURRENCY-CODE         PIC X(3).
           05  ACCT-STATUS-CODE           PIC X(3).
           05  ACCT-PRIORITY              PIC S9(9) COMP.
           05  ACCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-INSURED-NAME          PIC X(60).
           05  ACCT-FILLER          PIC X(26).
