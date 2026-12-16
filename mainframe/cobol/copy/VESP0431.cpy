      * ==================================================================
      * COPYBOOK : VESP0431 - BALTIC PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP0431.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(10).
           05  VESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESP-TREATY-REF            PIC X(12).
           05  VESP-QUANTITY              PIC S9(9) COMP.
           05  VESP-CREATED-TS            PIC X(26).
           05  VESP-COUNTRY-CODE          PIC X(2).
           05  VESP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESP-SETTLEMENT-DATE       PIC 9(8).
           05  VESP-SETTLEMENT-DATE-R REDEFINES VESP-SETTLEMENT-DATE.
               10  VESP-YYYY  PIC 9(4).
               10  VESP-MM    PIC 99.
               10  VESP-DD    PIC 99.
           05  VESP-INSURED-NAME          PIC X(60).
           05  VESP-VOYAGE-REF            PIC X(16).
           05  VESP-APPROVED-FLAG         PIC X.
           05  VESP-FILLER          PIC X(29).
