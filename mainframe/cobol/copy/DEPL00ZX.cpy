      * ==================================================================
      * COPYBOOK : DEPL00ZX - EMEA LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL00ZX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(16).
           05  DEPL-BROKER-REF            PIC X(14).
           05  DEPL-SURVEYOR-REF          PIC X(12).
           05  DEPL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPL-CREATED-TS            PIC X(26).
           05  DEPL-PRIORITY              PIC S9(9) COMP.
           05  DEPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPL-VOYAGE-REF            PIC X(16).
           05  DEPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPL-SETTLEMENT-DATE       PIC 9(8).
           05  DEPL-SETTLEMENT-DATE-R REDEFINES DEPL-SETTLEMENT-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-FILLER          PIC X(37).
