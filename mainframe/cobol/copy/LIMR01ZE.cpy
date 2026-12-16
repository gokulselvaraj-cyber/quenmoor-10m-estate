      * ==================================================================
      * COPYBOOK : LIMR01ZE - AMER REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR01ZE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMR-VESSEL-NAME           PIC X(40).
           05  LIMR-APPROVED-FLAG         PIC X.
           05  LIMR-BROKER-REF            PIC X(14).
           05  LIMR-SETTLEMENT-DATE       PIC 9(8).
           05  LIMR-SETTLEMENT-DATE-R REDEFINES LIMR-SETTLEMENT-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-UPDATED-TS            PIC X(26).
           05  LIMR-CREATED-BY            PIC X(12).
           05  LIMR-FILLER          PIC X(18).
