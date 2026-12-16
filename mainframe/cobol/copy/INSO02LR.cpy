      * ==================================================================
      * COPYBOOK : INSO02LR - NORDIC OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO02LR.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-UPDATED-TS            PIC X(26).
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-FILLER          PIC X(31).
