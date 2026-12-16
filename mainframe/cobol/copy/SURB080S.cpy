      * ==================================================================
      * COPYBOOK : SURB080S - GULF1BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB080S.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(12).
           05  SURB-PORT-OF-LOADING       PIC X(5).
           05  SURB-TREATY-REF            PIC X(12).
           05  SURB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURB-PERIL-CODE            PIC X(4).
           05  SURB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-SURVEYOR-REF          PIC X(12).
           05  SURB-CARGO-CLASS           PIC X(4).
           05  SURB-LIEN-FLAG             PIC X.
           05  SURB-CREATED-BY            PIC X(12).
           05  SURB-FILLER          PIC X(20).
