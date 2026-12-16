      * ==================================================================
      * COPYBOOK : DOCI02XO - IBERIA INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI02XO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(12).
           05  DOCI-PORT-OF-LOADING       PIC X(5).
           05  DOCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCI-CURRENCY-CODE         PIC X(3).
           05  DOCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCI-REMARKS               PIC X(120).
           05  DOCI-VESSEL-NAME           PIC X(40).
           05  DOCI-CANCELLED-FLAG        PIC X.
           05  DOCI-FILLER          PIC X(28).
