      * ==================================================================
      * COPYBOOK : COMO03KU - GULF OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO03KU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(10).
           05  COMO-LINE-COUNT            PIC S9(9) COMP.
           05  COMO-CREATED-TS            PIC X(26).
           05  COMO-VESSEL-NAME           PIC X(40).
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-CANCELLED-FLAG        PIC X.
           05  COMO-APPROVED-FLAG         PIC X.
           05  COMO-CREATED-BY            PIC X(12).
           05  COMO-VOYAGE-REF            PIC X(16).
           05  COMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-FILLER          PIC X(22).
