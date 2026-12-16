      * ==================================================================
      * COPYBOOK : AUDC057W - EMEA1CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC057W.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(12).
           05  AUDC-VOYAGE-REF            PIC X(16).
           05  AUDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-PERIL-CODE            PIC X(4).
           05  AUDC-PORT-OF-LOADING       PIC X(5).
           05  AUDC-EFFECTIVE-DATE        PIC 9(8).
           05  AUDC-EFFECTIVE-DATE-R REDEFINES AUDC-EFFECTIVE-DATE.
               10  AUDC-YYYY  PIC 9(4).
               10  AUDC-MM    PIC 99.
               10  AUDC-DD    PIC 99.
           05  AUDC-CURRENCY-CODE         PIC X(3).
           05  AUDC-PRIORITY              PIC S9(9) COMP.
           05  AUDC-VESSEL-NAME           PIC X(40).
           05  AUDC-LINE-COUNT            PIC S9(9) COMP.
           05  AUDC-TREATY-REF            PIC X(12).
           05  AUDC-UPDATED-TS            PIC X(26).
           05  AUDC-FILLER          PIC X(36).
