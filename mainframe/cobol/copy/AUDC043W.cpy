      * ==================================================================
      * COPYBOOK : AUDC043W - BALTIC CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC043W.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(10).
           05  AUDC-VOYAGE-REF            PIC X(16).
           05  AUDC-CARGO-CLASS           PIC X(4).
           05  AUDC-INSURED-NAME          PIC X(60).
           05  AUDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-APPROVED-FLAG         PIC X.
           05  AUDC-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDC-VESSEL-NAME           PIC X(40).
           05  AUDC-FILLER          PIC X(36).
