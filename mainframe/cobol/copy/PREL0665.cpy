      * ==================================================================
      * COPYBOOK : PREL0665 - AMER1LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL0665.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(10).
           05  PREL-PORT-OF-DISCHARGE     PIC X(5).
           05  PREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREL-INSURED-NAME          PIC X(60).
           05  PREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREL-COUNTRY-CODE          PIC X(2).
           05  PREL-VOYAGE-REF            PIC X(16).
           05  PREL-QUANTITY              PIC S9(9) COMP.
           05  PREL-CANCELLED-FLAG        PIC X.
           05  PREL-APPROVED-FLAG         PIC X.
           05  PREL-FILLER          PIC X(21).
