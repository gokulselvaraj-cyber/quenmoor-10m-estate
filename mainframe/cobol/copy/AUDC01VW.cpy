      * ==================================================================
      * COPYBOOK : AUDC01VW - AMER CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC01VW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(10).
           05  AUDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDC-UPDATED-TS            PIC X(26).
           05  AUDC-PRIORITY              PIC S9(9) COMP.
           05  AUDC-EXPIRY-DATE           PIC 9(8).
           05  AUDC-EXPIRY-DATE-R REDEFINES AUDC-EXPIRY-DATE.
               10  AUDC-YYYY  PIC 9(4).
               10  AUDC-MM    PIC 99.
               10  AUDC-DD    PIC 99.
           05  AUDC-SURVEYOR-REF          PIC X(12).
           05  AUDC-CANCELLED-FLAG        PIC X.
           05  AUDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-CURRENCY-CODE         PIC X(3).
           05  AUDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-FILLER          PIC X(36).
