      * ==================================================================
      * COPYBOOK : LIMO02OE - NORDIC OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO02OE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(10).
           05  LIMO-CANCELLED-FLAG        PIC X.
           05  LIMO-TREATY-REF            PIC X(12).
           05  LIMO-BROKER-REF            PIC X(14).
           05  LIMO-VESSEL-NAME           PIC X(40).
           05  LIMO-CREATED-BY            PIC X(12).
           05  LIMO-LINE-COUNT            PIC S9(9) COMP.
           05  LIMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMO-INSURED-NAME          PIC X(60).
           05  LIMO-PERIL-CODE            PIC X(4).
           05  LIMO-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMO-FILLER          PIC X(30).
