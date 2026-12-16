      * ==================================================================
      * COPYBOOK : DEDI01HJ - APAC INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI01HJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(16).
           05  DEDI-PORT-OF-LOADING       PIC X(5).
           05  DEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDI-COUNTRY-CODE          PIC X(2).
           05  DEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDI-CONTACT-EMAIL         PIC X(80).
           05  DEDI-TREATY-REF            PIC X(12).
           05  DEDI-INSURED-NAME          PIC X(60).
           05  DEDI-CREATED-TS            PIC X(26).
           05  DEDI-QUANTITY              PIC S9(9) COMP.
           05  DEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDI-FILLER          PIC X(23).
