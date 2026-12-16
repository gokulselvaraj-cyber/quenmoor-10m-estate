      * ==================================================================
      * COPYBOOK : EXCC02OF - NORDIC CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC02OF.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-STATUS-CODE           PIC X(3).
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-TREATY-REF            PIC X(12).
           05  EXCC-UPDATED-TS            PIC X(26).
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-SETTLEMENT-DATE       PIC 9(8).
           05  EXCC-SETTLEMENT-DATE-R REDEFINES EXCC-SETTLEMENT-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-CREATED-BY            PIC X(12).
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-FILLER          PIC X(31).
