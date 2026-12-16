      * ==================================================================
      * COPYBOOK : DOCI04LO - LEVANT INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI04LO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(12).
           05  DOCI-CANCELLED-FLAG        PIC X.
           05  DOCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCI-PRIORITY              PIC S9(9) COMP.
           05  DOCI-QUANTITY              PIC S9(9) COMP.
           05  DOCI-CREATED-BY            PIC X(12).
           05  DOCI-CARGO-CLASS           PIC X(4).
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-PORT-OF-LOADING       PIC X(5).
           05  DOCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCI-INSURED-NAME          PIC X(60).
           05  DOCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCI-VESSEL-NAME           PIC X(40).
           05  DOCI-FILLER          PIC X(28).
