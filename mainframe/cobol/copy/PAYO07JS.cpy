      * ==================================================================
      * COPYBOOK : PAYO07JS - IBERIA1OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO07JS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(12).
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-QUANTITY              PIC S9(9) COMP.
           05  PAYO-TREATY-REF            PIC X(12).
           05  PAYO-VESSEL-NAME           PIC X(40).
           05  PAYO-PORT-OF-LOADING       PIC X(5).
           05  PAYO-UPDATED-TS            PIC X(26).
           05  PAYO-COUNTRY-CODE          PIC X(2).
           05  PAYO-PERIL-CODE            PIC X(4).
           05  PAYO-CREATED-BY            PIC X(12).
           05  PAYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYO-CURRENCY-CODE         PIC X(3).
           05  PAYO-STATUS-CODE           PIC X(3).
           05  PAYO-FILLER          PIC X(32).
