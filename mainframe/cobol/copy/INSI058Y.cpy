      * ==================================================================
      * COPYBOOK : INSI058Y - EMEA1INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI058Y.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(26).
