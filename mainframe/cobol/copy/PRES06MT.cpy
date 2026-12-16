      * ==================================================================
      * COPYBOOK : PRES06MT - AMER1STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES06MT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRES-BROKER-REF            PIC X(14).
           05  PRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-INSURED-NAME          PIC X(60).
           05  PRES-VOYAGE-REF            PIC X(16).
           05  PRES-APPROVED-FLAG         PIC X.
           05  PRES-PORT-OF-LOADING       PIC X(5).
           05  PRES-FILLER          PIC X(21).
