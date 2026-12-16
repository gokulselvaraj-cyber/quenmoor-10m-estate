      * ==================================================================
      * COPYBOOK : BORP02LL - NORDIC PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP02LL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(12).
           05  BORP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORP-BROKER-REF            PIC X(14).
           05  BORP-VESSEL-NAME           PIC X(40).
           05  BORP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORP-CONTACT-EMAIL         PIC X(80).
           05  BORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-PORT-OF-LOADING       PIC X(5).
           05  BORP-FILLER          PIC X(25).
