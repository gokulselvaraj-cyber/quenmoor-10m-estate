      * ==================================================================
      * COPYBOOK : JOUM078Q - IBERIA1MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM078Q.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(10).
           05  JOUM-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUM-VESSEL-NAME           PIC X(40).
           05  JOUM-UPDATED-TS            PIC X(26).
           05  JOUM-CONTACT-EMAIL         PIC X(80).
           05  JOUM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUM-CREATED-BY            PIC X(12).
           05  JOUM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUM-PRIORITY              PIC S9(9) COMP.
           05  JOUM-PORT-OF-LOADING       PIC X(5).
           05  JOUM-CURRENCY-CODE         PIC X(3).
           05  JOUM-FILLER          PIC X(18).
