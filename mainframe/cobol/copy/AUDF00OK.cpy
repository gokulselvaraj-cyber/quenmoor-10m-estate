      * ==================================================================
      * COPYBOOK : AUDF00OK - EMEA FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF00OK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(10).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-QUANTITY              PIC S9(9) COMP.
           05  AUDF-INSURED-NAME          PIC X(60).
           05  AUDF-SETTLEMENT-DATE       PIC 9(8).
           05  AUDF-SETTLEMENT-DATE-R REDEFINES AUDF-SETTLEMENT-DATE.
               10  AUDF-YYYY  PIC 9(4).
               10  AUDF-MM    PIC 99.
               10  AUDF-DD    PIC 99.
           05  AUDF-CARGO-CLASS           PIC X(4).
           05  AUDF-PRIORITY              PIC S9(9) COMP.
           05  AUDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDF-REMARKS               PIC X(120).
           05  AUDF-COUNTRY-CODE          PIC X(2).
           05  AUDF-VOYAGE-REF            PIC X(16).
           05  AUDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-FILLER          PIC X(36).
