      * ==================================================================
      * COPYBOOK : PRES00IT - STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES00IT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(16).
           05  PRES-REMARKS               PIC X(120).
           05  PRES-QUANTITY              PIC S9(9) COMP.
           05  PRES-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRES-PORT-OF-DISCHARGE     PIC X(5).
           05  PRES-BROKER-REF            PIC X(14).
           05  PRES-CURRENCY-CODE         PIC X(3).
           05  PRES-CANCELLED-FLAG        PIC X.
           05  PRES-FILLER          PIC X(21).
