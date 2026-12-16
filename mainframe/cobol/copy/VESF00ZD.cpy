      * ==================================================================
      * COPYBOOK : VESF00ZD - EMEA FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF00ZD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(10).
           05  VESF-INSURED-NAME          PIC X(60).
           05  VESF-QUANTITY              PIC S9(9) COMP.
           05  VESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESF-LIEN-FLAG             PIC X.
           05  VESF-CONTACT-EMAIL         PIC X(80).
           05  VESF-PORT-OF-DISCHARGE     PIC X(5).
           05  VESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESF-PRIORITY              PIC S9(9) COMP.
           05  VESF-FILLER          PIC X(17).
