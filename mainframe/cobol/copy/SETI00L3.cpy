      * ==================================================================
      * COPYBOOK : SETI00L3 - EMEA INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI00L3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-APPROVED-FLAG         PIC X.
           05  SETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETI-PRIORITY              PIC S9(9) COMP.
           05  SETI-LINE-COUNT            PIC S9(9) COMP.
           05  SETI-STATUS-CODE           PIC X(3).
           05  SETI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETI-COUNTRY-CODE          PIC X(2).
           05  SETI-CARGO-CLASS           PIC X(4).
           05  SETI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETI-CREATED-TS            PIC X(26).
           05  SETI-VESSEL-NAME           PIC X(40).
           05  SETI-INSURED-NAME          PIC X(60).
           05  SETI-FILLER          PIC X(31).
