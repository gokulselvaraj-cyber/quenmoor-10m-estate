      * ==================================================================
      * COPYBOOK : POLS07EO - IBERIA1STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS07EO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(16).
           05  POLS-CREATED-BY            PIC X(12).
           05  POLS-SURVEYOR-REF          PIC X(12).
           05  POLS-BROKER-REF            PIC X(14).
           05  POLS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLS-VESSEL-NAME           PIC X(40).
           05  POLS-PORT-OF-DISCHARGE     PIC X(5).
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-FILLER          PIC X(16).
