      * ==================================================================
      * COPYBOOK : ENDR0415 - BALTIC REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR0415.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(10).
           05  ENDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDR-REMARKS               PIC X(120).
           05  ENDR-SURVEYOR-REF          PIC X(12).
           05  ENDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDR-CARGO-CLASS           PIC X(4).
           05  ENDR-CANCELLED-FLAG        PIC X.
           05  ENDR-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDR-LINE-COUNT            PIC S9(9) COMP.
           05  ENDR-INSURED-NAME          PIC X(60).
           05  ENDR-FILLER          PIC X(33).
