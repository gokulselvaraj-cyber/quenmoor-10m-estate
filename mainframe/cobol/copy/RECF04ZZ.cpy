      * ==================================================================
      * COPYBOOK : RECF04ZZ - LEVANT FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF04ZZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-VESSEL-NAME           PIC X(40).
           05  RECF-VOYAGE-REF            PIC X(16).
           05  RECF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECF-CREATED-TS            PIC X(26).
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-CARGO-CLASS           PIC X(4).
           05  RECF-FILLER          PIC X(39).
