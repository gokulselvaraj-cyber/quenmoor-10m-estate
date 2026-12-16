      * ==================================================================
      * COPYBOOK : ACCM00RY - EMEA MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM00RY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(12).
           05  ACCM-QUANTITY              PIC S9(9) COMP.
           05  ACCM-TREATY-REF            PIC X(12).
           05  ACCM-CREATED-BY            PIC X(12).
           05  ACCM-SETTLEMENT-DATE       PIC 9(8).
           05  ACCM-SETTLEMENT-DATE-R REDEFINES ACCM-SETTLEMENT-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCM-BROKER-REF            PIC X(14).
           05  ACCM-CREATED-TS            PIC X(26).
           05  ACCM-FILLER          PIC X(38).
