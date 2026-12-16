      * ==================================================================
      * COPYBOOK : CERM04LN - LEVANT MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM04LN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(10).
           05  CERM-CARGO-CLASS           PIC X(4).
           05  CERM-COUNTRY-CODE          PIC X(2).
           05  CERM-CANCELLED-FLAG        PIC X.
           05  CERM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERM-VOYAGE-REF            PIC X(16).
           05  CERM-STATUS-CODE           PIC X(3).
           05  CERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-TREATY-REF            PIC X(12).
           05  CERM-UPDATED-TS            PIC X(26).
           05  CERM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERM-LIEN-FLAG             PIC X.
           05  CERM-VESSEL-NAME           PIC X(40).
           05  CERM-FILLER          PIC X(27).
