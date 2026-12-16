      * ==================================================================
      * COPYBOOK : PREI06L5 - AMER1INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI06L5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(10).
           05  PREI-UPDATED-TS            PIC X(26).
           05  PREI-COUNTRY-CODE          PIC X(2).
           05  PREI-QUANTITY              PIC S9(9) COMP.
           05  PREI-CONTACT-EMAIL         PIC X(80).
           05  PREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREI-APPROVED-FLAG         PIC X.
           05  PREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREI-PRIORITY              PIC S9(9) COMP.
           05  PREI-FILLER          PIC X(33).
