      * ==================================================================
      * COPYBOOK : POLO01MC - APAC OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO01MC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(10).
           05  POLO-SURVEYOR-REF          PIC X(12).
           05  POLO-VOYAGE-REF            PIC X(16).
           05  POLO-CREATED-BY            PIC X(12).
           05  POLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLO-COUNTRY-CODE          PIC X(2).
           05  POLO-PERIL-CODE            PIC X(4).
           05  POLO-UPDATED-TS            PIC X(26).
           05  POLO-LIEN-FLAG             PIC X.
           05  POLO-APPROVED-FLAG         PIC X.
           05  POLO-PORT-OF-LOADING       PIC X(5).
           05  POLO-FILLER          PIC X(28).
