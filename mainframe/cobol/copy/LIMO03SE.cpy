      * ==================================================================
      * COPYBOOK : LIMO03SE - GULF OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO03SE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(16).
           05  LIMO-APPROVED-FLAG         PIC X.
           05  LIMO-VESSEL-NAME           PIC X(40).
           05  LIMO-CURRENCY-CODE         PIC X(3).
           05  LIMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMO-LINE-COUNT            PIC S9(9) COMP.
           05  LIMO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMO-FILLER          PIC X(30).
