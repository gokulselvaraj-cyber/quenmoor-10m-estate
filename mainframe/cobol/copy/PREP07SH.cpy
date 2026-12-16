      * ==================================================================
      * COPYBOOK : PREP07SH - GULF1PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP07SH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(12).
           05  PREP-PORT-OF-LOADING       PIC X(5).
           05  PREP-CONTACT-EMAIL         PIC X(80).
           05  PREP-STATUS-CODE           PIC X(3).
           05  PREP-LIEN-FLAG             PIC X.
           05  PREP-VESSEL-NAME           PIC X(40).
           05  PREP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREP-QUANTITY              PIC S9(9) COMP.
           05  PREP-FILLER          PIC X(33).
