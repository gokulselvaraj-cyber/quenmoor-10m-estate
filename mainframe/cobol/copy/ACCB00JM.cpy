      * ==================================================================
      * COPYBOOK : ACCB00JM - BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB00JM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(10).
           05  ACCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCB-CARGO-CLASS           PIC X(4).
           05  ACCB-STATUS-CODE           PIC X(3).
           05  ACCB-SETTLEMENT-DATE       PIC 9(8).
           05  ACCB-SETTLEMENT-DATE-R REDEFINES ACCB-SETTLEMENT-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-EXPIRY-DATE           PIC 9(8).
           05  ACCB-EXPIRY-DATE-R REDEFINES ACCB-EXPIRY-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-LINE-COUNT            PIC S9(9) COMP.
           05  ACCB-FILLER          PIC X(26).
