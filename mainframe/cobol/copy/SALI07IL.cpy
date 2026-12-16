      * ==================================================================
      * COPYBOOK : SALI07IL - IBERIA1INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI07IL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALI-PORT-OF-DISCHARGE     PIC X(5).
           05  SALI-PRIORITY              PIC S9(9) COMP.
           05  SALI-INSURED-NAME          PIC X(60).
           05  SALI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALI-CONTACT-EMAIL         PIC X(80).
           05  SALI-TREATY-REF            PIC X(12).
           05  SALI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALI-CURRENCY-CODE         PIC X(3).
           05  SALI-LIEN-FLAG             PIC X.
           05  SALI-FILLER          PIC X(37).
