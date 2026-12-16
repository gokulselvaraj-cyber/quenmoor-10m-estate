      * ==================================================================
      * COPYBOOK : RECL05H8 - EMEA1LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL05H8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-PRIORITY              PIC S9(9) COMP.
           05  RECL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-VOYAGE-REF            PIC X(16).
           05  RECL-BROKER-REF            PIC X(14).
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECL-VESSEL-NAME           PIC X(40).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-FILLER          PIC X(36).
