      * ==================================================================
      * COPYBOOK : RECC03FB - GULF CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC03FB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(10).
           05  RECC-TREATY-REF            PIC X(12).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECC-LINE-COUNT            PIC S9(9) COMP.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-EXPIRY-DATE           PIC 9(8).
           05  RECC-EXPIRY-DATE-R REDEFINES RECC-EXPIRY-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-FILLER          PIC X(39).
