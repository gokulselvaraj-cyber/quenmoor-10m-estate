      * ==================================================================
      * COPYBOOK : CANT016U - APAC TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT016U.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-CREATED-TS            PIC X(26).
           05  CANT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANT-CANCELLED-FLAG        PIC X.
           05  CANT-BROKER-REF            PIC X(14).
           05  CANT-SETTLEMENT-DATE       PIC 9(8).
           05  CANT-SETTLEMENT-DATE-R REDEFINES CANT-SETTLEMENT-DATE.
               10  CANT-YYYY  PIC 9(4).
               10  CANT-MM    PIC 99.
               10  CANT-DD    PIC 99.
           05  CANT-PRIORITY              PIC S9(9) COMP.
           05  CANT-LIEN-FLAG             PIC X.
           05  CANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANT-EFFECTIVE-DATE        PIC 9(8).
           05  CANT-EFFECTIVE-DATE-R REDEFINES CANT-EFFECTIVE-DATE.
               10  CANT-YYYY  PIC 9(4).
               10  CANT-MM    PIC 99.
               10  CANT-DD    PIC 99.
           05  CANT-CREATED-BY            PIC X(12).
           05  CANT-FILLER          PIC X(22).
