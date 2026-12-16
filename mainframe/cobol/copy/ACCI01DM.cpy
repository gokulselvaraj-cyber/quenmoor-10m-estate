      * ==================================================================
      * COPYBOOK : ACCI01DM - APAC INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI01DM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCI-CANCELLED-FLAG        PIC X.
           05  ACCI-VOYAGE-REF            PIC X(16).
           05  ACCI-CARGO-CLASS           PIC X(4).
           05  ACCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCI-TREATY-REF            PIC X(12).
           05  ACCI-LIEN-FLAG             PIC X.
           05  ACCI-FILLER          PIC X(26).
