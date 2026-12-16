      * ==================================================================
      * COPYBOOK : INSO07LR - IBERIA1OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO07LR.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-REMARKS               PIC X(120).
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-SETTLEMENT-DATE       PIC 9(8).
           05  INSO-SETTLEMENT-DATE-R REDEFINES INSO-SETTLEMENT-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-FILLER          PIC X(31).
