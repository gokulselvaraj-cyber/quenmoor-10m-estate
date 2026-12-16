      * ==================================================================
      * COPYBOOK : VESF01JD - APAC FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF01JD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(16).
           05  VESF-CANCELLED-FLAG        PIC X.
           05  VESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESF-UPDATED-TS            PIC X(26).
           05  VESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESF-BROKER-REF            PIC X(14).
           05  VESF-TREATY-REF            PIC X(12).
           05  VESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESF-REMARKS               PIC X(120).
           05  VESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESF-COUNTRY-CODE          PIC X(2).
           05  VESF-FILLER          PIC X(17).
