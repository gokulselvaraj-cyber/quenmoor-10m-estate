      * ==================================================================
      * COPYBOOK : RENB06BT - AMER1BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB06BT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-PORT-OF-DISCHARGE     PIC X(5).
           05  RENB-INSURED-NAME          PIC X(60).
           05  RENB-EFFECTIVE-DATE        PIC 9(8).
           05  RENB-EFFECTIVE-DATE-R REDEFINES RENB-EFFECTIVE-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-CANCELLED-FLAG        PIC X.
           05  RENB-VESSEL-NAME           PIC X(40).
           05  RENB-QUANTITY              PIC S9(9) COMP.
           05  RENB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENB-FILLER          PIC X(33).
