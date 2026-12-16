      * ==================================================================
      * COPYBOOK : PORL05R2 - APAC1LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL05R2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(16).
           05  PORL-PRIORITY              PIC S9(9) COMP.
           05  PORL-CANCELLED-FLAG        PIC X.
           05  PORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORL-LINE-COUNT            PIC S9(9) COMP.
           05  PORL-CARGO-CLASS           PIC X(4).
           05  PORL-INSURED-NAME          PIC X(60).
           05  PORL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORL-APPROVED-FLAG         PIC X.
           05  PORL-FILLER          PIC X(30).
