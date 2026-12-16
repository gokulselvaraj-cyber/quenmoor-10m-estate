      * ==================================================================
      * COPYBOOK : DEDF0057 - FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF0057.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(16).
           05  DEDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDF-CARGO-CLASS           PIC X(4).
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-QUANTITY              PIC S9(9) COMP.
           05  DEDF-VESSEL-NAME           PIC X(40).
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-PRIORITY              PIC S9(9) COMP.
           05  DEDF-STATUS-CODE           PIC X(3).
           05  DEDF-UPDATED-TS            PIC X(26).
           05  DEDF-FILLER          PIC X(35).
