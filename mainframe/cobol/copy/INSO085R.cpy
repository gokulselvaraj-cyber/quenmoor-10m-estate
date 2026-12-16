      * ==================================================================
      * COPYBOOK : INSO085R - GULF1OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO085R.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-PORT-OF-LOADING       PIC X(5).
           05  INSO-FILLER          PIC X(31).
