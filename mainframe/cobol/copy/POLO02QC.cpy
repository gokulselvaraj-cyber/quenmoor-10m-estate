      * ==================================================================
      * COPYBOOK : POLO02QC - NORDIC OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO02QC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(16).
           05  POLO-TREATY-REF            PIC X(12).
           05  POLO-PORT-OF-LOADING       PIC X(5).
           05  POLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLO-PERIL-CODE            PIC X(4).
           05  POLO-REMARKS               PIC X(120).
           05  POLO-CARGO-CLASS           PIC X(4).
           05  POLO-CURRENCY-CODE         PIC X(3).
           05  POLO-EXPIRY-DATE           PIC 9(8).
           05  POLO-EXPIRY-DATE-R REDEFINES POLO-EXPIRY-DATE.
               10  POLO-YYYY  PIC 9(4).
               10  POLO-MM    PIC 99.
               10  POLO-DD    PIC 99.
           05  POLO-QUANTITY              PIC S9(9) COMP.
           05  POLO-BROKER-REF            PIC X(14).
           05  POLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLO-FILLER          PIC X(28).
