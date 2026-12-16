      * ==================================================================
      * COPYBOOK : INSC03ZY - BALTIC CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC03ZY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-FILLER          PIC X(38).
