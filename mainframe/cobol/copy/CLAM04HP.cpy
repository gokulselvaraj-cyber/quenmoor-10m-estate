      * ==================================================================
      * COPYBOOK : CLAM04HP - LEVANT MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM04HP.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-STATUS-CODE           PIC X(3).
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-FILLER          PIC X(29).
