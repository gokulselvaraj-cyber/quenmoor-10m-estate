      * ==================================================================
      * COPYBOOK : POLM03ZC - BALTIC MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM03ZC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(10).
           05  POLM-SETTLEMENT-DATE       PIC 9(8).
           05  POLM-SETTLEMENT-DATE-R REDEFINES POLM-SETTLEMENT-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-SURVEYOR-REF          PIC X(12).
           05  POLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLM-QUANTITY              PIC S9(9) COMP.
           05  POLM-LINE-COUNT            PIC S9(9) COMP.
           05  POLM-CANCELLED-FLAG        PIC X.
           05  POLM-PORT-OF-DISCHARGE     PIC X(5).
           05  POLM-FILLER          PIC X(16).
