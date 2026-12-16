      * ==================================================================
      * COPYBOOK : EXCT03K3 - GULF TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT03K3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-EXPIRY-DATE           PIC 9(8).
           05  EXCT-EXPIRY-DATE-R REDEFINES EXCT-EXPIRY-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-SETTLEMENT-DATE       PIC 9(8).
           05  EXCT-SETTLEMENT-DATE-R REDEFINES EXCT-SETTLEMENT-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-BROKER-REF            PIC X(14).
           05  EXCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCT-UPDATED-TS            PIC X(26).
           05  EXCT-FILLER          PIC X(19).
