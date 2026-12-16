      * ==================================================================
      * COPYBOOK : LIMR047E - BALTIC REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR047E.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-EFFECTIVE-DATE        PIC 9(8).
           05  LIMR-EFFECTIVE-DATE-R REDEFINES LIMR-EFFECTIVE-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-TREATY-REF            PIC X(12).
           05  LIMR-CREATED-TS            PIC X(26).
           05  LIMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMR-QUANTITY              PIC S9(9) COMP.
           05  LIMR-CREATED-BY            PIC X(12).
           05  LIMR-CANCELLED-FLAG        PIC X.
           05  LIMR-PORT-OF-LOADING       PIC X(5).
           05  LIMR-FILLER          PIC X(18).
