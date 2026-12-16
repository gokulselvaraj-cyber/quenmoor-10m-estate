      * ==================================================================
      * COPYBOOK : RECL04D8 - BALTIC LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL04D8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(16).
           05  RECL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECL-BROKER-REF            PIC X(14).
           05  RECL-VESSEL-NAME           PIC X(40).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECL-SURVEYOR-REF          PIC X(12).
           05  RECL-INSURED-NAME          PIC X(60).
           05  RECL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-STATUS-CODE           PIC X(3).
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-FILLER          PIC X(36).
