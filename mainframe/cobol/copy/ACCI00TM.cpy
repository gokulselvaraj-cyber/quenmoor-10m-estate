      * ==================================================================
      * COPYBOOK : ACCI00TM - EMEA INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI00TM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCI-LIEN-FLAG             PIC X.
           05  ACCI-BROKER-REF            PIC X(14).
           05  ACCI-QUANTITY              PIC S9(9) COMP.
           05  ACCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCI-CURRENCY-CODE         PIC X(3).
           05  ACCI-UPDATED-TS            PIC X(26).
           05  ACCI-CREATED-BY            PIC X(12).
           05  ACCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCI-FILLER          PIC X(26).
