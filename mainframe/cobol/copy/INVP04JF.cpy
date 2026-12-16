      * ==================================================================
      * COPYBOOK : INVP04JF - LEVANT PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP04JF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(12).
           05  INVP-CANCELLED-FLAG        PIC X.
           05  INVP-TREATY-REF            PIC X(12).
           05  INVP-LINE-COUNT            PIC S9(9) COMP.
           05  INVP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVP-QUANTITY              PIC S9(9) COMP.
           05  INVP-CURRENCY-CODE         PIC X(3).
           05  INVP-SETTLEMENT-DATE       PIC 9(8).
           05  INVP-SETTLEMENT-DATE-R REDEFINES INVP-SETTLEMENT-DATE.
               10  INVP-YYYY  PIC 9(4).
               10  INVP-MM    PIC 99.
               10  INVP-DD    PIC 99.
           05  INVP-FILLER          PIC X(19).
