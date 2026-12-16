      * ==================================================================
      * COPYBOOK : POLO07QC - IBERIA1OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO07QC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(10).
           05  POLO-COUNTRY-CODE          PIC X(2).
           05  POLO-PRIORITY              PIC S9(9) COMP.
           05  POLO-EFFECTIVE-DATE        PIC 9(8).
           05  POLO-EFFECTIVE-DATE-R REDEFINES POLO-EFFECTIVE-DATE.
               10  POLO-YYYY  PIC 9(4).
               10  POLO-MM    PIC 99.
               10  POLO-DD    PIC 99.
           05  POLO-CARGO-CLASS           PIC X(4).
           05  POLO-SURVEYOR-REF          PIC X(12).
           05  POLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLO-PERIL-CODE            PIC X(4).
           05  POLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLO-CREATED-TS            PIC X(26).
           05  POLO-PORT-OF-DISCHARGE     PIC X(5).
           05  POLO-VOYAGE-REF            PIC X(16).
           05  POLO-FILLER          PIC X(28).
