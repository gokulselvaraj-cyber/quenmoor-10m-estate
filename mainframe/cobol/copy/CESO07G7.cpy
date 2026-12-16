      * ==================================================================
      * COPYBOOK : CESO07G7 - IBERIA1OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO07G7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(12).
           05  CESO-LIEN-FLAG             PIC X.
           05  CESO-VESSEL-NAME           PIC X(40).
           05  CESO-TREATY-REF            PIC X(12).
           05  CESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESO-INSURED-NAME          PIC X(60).
           05  CESO-PORT-OF-DISCHARGE     PIC X(5).
           05  CESO-STATUS-CODE           PIC X(3).
           05  CESO-QUANTITY              PIC S9(9) COMP.
           05  CESO-CONTACT-EMAIL         PIC X(80).
           05  CESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESO-PERIL-CODE            PIC X(4).
           05  CESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESO-FILLER          PIC X(23).
