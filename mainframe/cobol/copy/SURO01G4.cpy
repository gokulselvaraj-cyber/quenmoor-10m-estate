      * ==================================================================
      * COPYBOOK : SURO01G4 - APAC OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO01G4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-PRIORITY              PIC S9(9) COMP.
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-REMARKS               PIC X(120).
           05  SURO-VESSEL-NAME           PIC X(40).
           05  SURO-QUANTITY              PIC S9(9) COMP.
           05  SURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURO-CONTACT-EMAIL         PIC X(80).
           05  SURO-CREATED-TS            PIC X(26).
           05  SURO-TREATY-REF            PIC X(12).
           05  SURO-PERIL-CODE            PIC X(4).
           05  SURO-FILLER          PIC X(20).
