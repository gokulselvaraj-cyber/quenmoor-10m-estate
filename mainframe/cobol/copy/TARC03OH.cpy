      * ==================================================================
      * COPYBOOK : TARC03OH - GULF CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC03OH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(12).
           05  TARC-CREATED-BY            PIC X(12).
           05  TARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARC-LINE-COUNT            PIC S9(9) COMP.
           05  TARC-PRIORITY              PIC S9(9) COMP.
           05  TARC-TREATY-REF            PIC X(12).
           05  TARC-INSURED-NAME          PIC X(60).
           05  TARC-LIEN-FLAG             PIC X.
           05  TARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARC-BROKER-REF            PIC X(14).
           05  TARC-FILLER          PIC X(33).
