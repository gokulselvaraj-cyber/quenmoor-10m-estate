      * ==================================================================
      * COPYBOOK : POLO08AC - GULF1OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO08AC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(12).
           05  POLO-CARGO-CLASS           PIC X(4).
           05  POLO-PRIORITY              PIC S9(9) COMP.
           05  POLO-APPROVED-FLAG         PIC X.
           05  POLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLO-VOYAGE-REF            PIC X(16).
           05  POLO-EFFECTIVE-DATE        PIC 9(8).
           05  POLO-EFFECTIVE-DATE-R REDEFINES POLO-EFFECTIVE-DATE.
               10  POLO-YYYY  PIC 9(4).
               10  POLO-MM    PIC 99.
               10  POLO-DD    PIC 99.
           05  POLO-INSURED-NAME          PIC X(60).
           05  POLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLO-BROKER-REF            PIC X(14).
           05  POLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLO-LIEN-FLAG             PIC X.
           05  POLO-FILLER          PIC X(28).
