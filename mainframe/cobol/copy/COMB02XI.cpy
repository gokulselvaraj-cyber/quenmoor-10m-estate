      * ==================================================================
      * COPYBOOK : COMB02XI - IBERIA BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB02XI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(16).
           05  COMB-EXPIRY-DATE           PIC 9(8).
           05  COMB-EXPIRY-DATE-R REDEFINES COMB-EXPIRY-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-CREATED-TS            PIC X(26).
           05  COMB-COUNTRY-CODE          PIC X(2).
           05  COMB-STATUS-CODE           PIC X(3).
           05  COMB-PORT-OF-LOADING       PIC X(5).
           05  COMB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMB-QUANTITY              PIC S9(9) COMP.
           05  COMB-FILLER          PIC X(22).
