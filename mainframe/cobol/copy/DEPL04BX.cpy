      * ==================================================================
      * COPYBOOK : DEPL04BX - BALTIC LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL04BX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(16).
           05  DEPL-VESSEL-NAME           PIC X(40).
           05  DEPL-LIEN-FLAG             PIC X.
           05  DEPL-CREATED-TS            PIC X(26).
           05  DEPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPL-SETTLEMENT-DATE       PIC 9(8).
           05  DEPL-SETTLEMENT-DATE-R REDEFINES DEPL-SETTLEMENT-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPL-INSURED-NAME          PIC X(60).
           05  DEPL-PRIORITY              PIC S9(9) COMP.
           05  DEPL-UPDATED-TS            PIC X(26).
           05  DEPL-FILLER          PIC X(37).
