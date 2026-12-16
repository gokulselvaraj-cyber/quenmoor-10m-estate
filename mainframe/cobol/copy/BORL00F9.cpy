      * ==================================================================
      * COPYBOOK : BORL00F9 - LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL00F9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(12).
           05  BORL-EXPIRY-DATE           PIC 9(8).
           05  BORL-EXPIRY-DATE-R REDEFINES BORL-EXPIRY-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-CONTACT-EMAIL         PIC X(80).
           05  BORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORL-CARGO-CLASS           PIC X(4).
           05  BORL-QUANTITY              PIC S9(9) COMP.
           05  BORL-UPDATED-TS            PIC X(26).
           05  BORL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-REMARKS               PIC X(120).
           05  BORL-VOYAGE-REF            PIC X(16).
           05  BORL-FILLER          PIC X(37).
