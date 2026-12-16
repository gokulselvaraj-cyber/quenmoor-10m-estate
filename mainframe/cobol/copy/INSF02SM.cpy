      * ==================================================================
      * COPYBOOK : INSF02SM - IBERIA FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF02SM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-UPDATED-TS            PIC X(26).
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-FILLER          PIC X(38).
