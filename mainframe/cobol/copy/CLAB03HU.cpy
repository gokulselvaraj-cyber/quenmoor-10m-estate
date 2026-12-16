      * ==================================================================
      * COPYBOOK : CLAB03HU - GULF BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB03HU.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-PRIORITY              PIC S9(9) COMP.
           05  CLAB-CARGO-CLASS           PIC X(4).
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-TREATY-REF            PIC X(12).
           05  CLAB-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAB-CREATED-BY            PIC X(12).
           05  CLAB-LIEN-FLAG             PIC X.
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAB-FILLER          PIC X(34).
