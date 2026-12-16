      * ==================================================================
      * COPYBOOK : PRES03UT - GULF STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES03UT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-UPDATED-TS            PIC X(26).
           05  PRES-VESSEL-NAME           PIC X(40).
           05  PRES-PRIORITY              PIC S9(9) COMP.
           05  PRES-CONTACT-EMAIL         PIC X(80).
           05  PRES-CANCELLED-FLAG        PIC X.
           05  PRES-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRES-CREATED-BY            PIC X(12).
           05  PRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-PORT-OF-DISCHARGE     PIC X(5).
           05  PRES-CURRENCY-CODE         PIC X(3).
           05  PRES-FILLER          PIC X(21).
