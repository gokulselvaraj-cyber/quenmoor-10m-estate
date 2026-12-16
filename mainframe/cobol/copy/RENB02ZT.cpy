      * ==================================================================
      * COPYBOOK : RENB02ZT - IBERIA BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB02ZT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(10).
           05  RENB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENB-VESSEL-NAME           PIC X(40).
           05  RENB-PRIORITY              PIC S9(9) COMP.
           05  RENB-EXPIRY-DATE           PIC 9(8).
           05  RENB-EXPIRY-DATE-R REDEFINES RENB-EXPIRY-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-PORT-OF-LOADING       PIC X(5).
           05  RENB-CONTACT-EMAIL         PIC X(80).
           05  RENB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENB-FILLER          PIC X(33).
