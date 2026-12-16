      * ==================================================================
      * COPYBOOK : ACCL07MM - IBERIA1LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL07MM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(16).
           05  ACCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-PRIORITY              PIC S9(9) COMP.
           05  ACCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCL-SURVEYOR-REF          PIC X(12).
           05  ACCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-UPDATED-TS            PIC X(26).
           05  ACCL-REMARKS               PIC X(120).
           05  ACCL-LIEN-FLAG             PIC X.
           05  ACCL-FILLER          PIC X(38).
