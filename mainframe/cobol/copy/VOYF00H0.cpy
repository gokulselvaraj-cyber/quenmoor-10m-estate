      * ==================================================================
      * COPYBOOK : VOYF00H0 - FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF00H0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(16).
           05  VOYF-PERIL-CODE            PIC X(4).
           05  VOYF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYF-TREATY-REF            PIC X(12).
           05  VOYF-UPDATED-TS            PIC X(26).
           05  VOYF-APPROVED-FLAG         PIC X.
           05  VOYF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYF-BROKER-REF            PIC X(14).
           05  VOYF-VOYAGE-REF            PIC X(16).
           05  VOYF-SETTLEMENT-DATE       PIC 9(8).
           05  VOYF-SETTLEMENT-DATE-R REDEFINES VOYF-SETTLEMENT-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYF-FILLER          PIC X(28).
