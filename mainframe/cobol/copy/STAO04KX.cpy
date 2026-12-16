      * ==================================================================
      * COPYBOOK : STAO04KX - LEVANT OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO04KX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(12).
           05  STAO-VESSEL-NAME           PIC X(40).
           05  STAO-PRIORITY              PIC S9(9) COMP.
           05  STAO-CANCELLED-FLAG        PIC X.
           05  STAO-TREATY-REF            PIC X(12).
           05  STAO-QUANTITY              PIC S9(9) COMP.
           05  STAO-REMARKS               PIC X(120).
           05  STAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAO-UPDATED-TS            PIC X(26).
           05  STAO-CARGO-CLASS           PIC X(4).
           05  STAO-LINE-COUNT            PIC S9(9) COMP.
           05  STAO-FILLER          PIC X(25).
