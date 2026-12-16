      * ==================================================================
      * COPYBOOK : CLAI04JD - LEVANT INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI04JD.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-PRIORITY              PIC S9(9) COMP.
           05  CLAI-VESSEL-NAME           PIC X(40).
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-CREATED-TS            PIC X(26).
           05  CLAI-FILLER          PIC X(17).
