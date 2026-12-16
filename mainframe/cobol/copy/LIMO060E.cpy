      * ==================================================================
      * COPYBOOK : LIMO060E - APAC1OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO060E.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(16).
           05  LIMO-QUANTITY              PIC S9(9) COMP.
           05  LIMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMO-VESSEL-NAME           PIC X(40).
           05  LIMO-VOYAGE-REF            PIC X(16).
           05  LIMO-APPROVED-FLAG         PIC X.
           05  LIMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMO-INSURED-NAME          PIC X(60).
           05  LIMO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMO-SURVEYOR-REF          PIC X(12).
           05  LIMO-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMO-CANCELLED-FLAG        PIC X.
           05  LIMO-FILLER          PIC X(30).
