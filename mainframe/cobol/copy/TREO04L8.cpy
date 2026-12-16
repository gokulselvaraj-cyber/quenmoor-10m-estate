      * ==================================================================
      * COPYBOOK : TREO04L8 - LEVANT OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO04L8.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(16).
           05  TREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREO-LIEN-FLAG             PIC X.
           05  TREO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREO-CREATED-BY            PIC X(12).
           05  TREO-CURRENCY-CODE         PIC X(3).
           05  TREO-CREATED-TS            PIC X(26).
           05  TREO-REMARKS               PIC X(120).
           05  TREO-STATUS-CODE           PIC X(3).
           05  TREO-PRIORITY              PIC S9(9) COMP.
           05  TREO-PORT-OF-LOADING       PIC X(5).
           05  TREO-SETTLEMENT-DATE       PIC 9(8).
           05  TREO-SETTLEMENT-DATE-R REDEFINES TREO-SETTLEMENT-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-TREATY-REF            PIC X(12).
           05  TREO-FILLER          PIC X(36).
