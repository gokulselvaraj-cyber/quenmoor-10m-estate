      * ==================================================================
      * COPYBOOK : POLI04L0 - LEVANT INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI04L0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(16).
           05  POLI-PORT-OF-DISCHARGE     PIC X(5).
           05  POLI-CURRENCY-CODE         PIC X(3).
           05  POLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLI-PERIL-CODE            PIC X(4).
           05  POLI-STATUS-CODE           PIC X(3).
           05  POLI-EFFECTIVE-DATE        PIC 9(8).
           05  POLI-EFFECTIVE-DATE-R REDEFINES POLI-EFFECTIVE-DATE.
               10  POLI-YYYY  PIC 9(4).
               10  POLI-MM    PIC 99.
               10  POLI-DD    PIC 99.
           05  POLI-CREATED-BY            PIC X(12).
           05  POLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLI-EXPIRY-DATE           PIC 9(8).
           05  POLI-EXPIRY-DATE-R REDEFINES POLI-EXPIRY-DATE.
               10  POLI-YYYY  PIC 9(4).
               10  POLI-MM    PIC 99.
               10  POLI-DD    PIC 99.
           05  POLI-CARGO-CLASS           PIC X(4).
           05  POLI-PRIORITY              PIC S9(9) COMP.
           05  POLI-FILLER          PIC X(28).
