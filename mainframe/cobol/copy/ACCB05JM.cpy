      * ==================================================================
      * COPYBOOK : ACCB05JM - EMEA1BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB05JM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(16).
           05  ACCB-APPROVED-FLAG         PIC X.
           05  ACCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCB-LIEN-FLAG             PIC X.
           05  ACCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCB-UPDATED-TS            PIC X(26).
           05  ACCB-QUANTITY              PIC S9(9) COMP.
           05  ACCB-TREATY-REF            PIC X(12).
           05  ACCB-SETTLEMENT-DATE       PIC 9(8).
           05  ACCB-SETTLEMENT-DATE-R REDEFINES ACCB-SETTLEMENT-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-REMARKS               PIC X(120).
           05  ACCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCB-FILLER          PIC X(26).
