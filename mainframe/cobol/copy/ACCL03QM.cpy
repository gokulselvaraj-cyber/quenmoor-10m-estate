      * ==================================================================
      * COPYBOOK : ACCL03QM - GULF LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL03QM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(16).
           05  ACCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCL-LIEN-FLAG             PIC X.
           05  ACCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-COUNTRY-CODE          PIC X(2).
           05  ACCL-CREATED-BY            PIC X(12).
           05  ACCL-APPROVED-FLAG         PIC X.
           05  ACCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCL-FILLER          PIC X(38).
