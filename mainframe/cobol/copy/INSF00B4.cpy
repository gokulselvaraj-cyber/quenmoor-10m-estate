      * ==================================================================
      * COPYBOOK : INSF00B4 - FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF00B4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-CANCELLED-FLAG        PIC X.
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-UPDATED-TS            PIC X(26).
           05  INSF-VESSEL-NAME           PIC X(40).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-FILLER          PIC X(32).
