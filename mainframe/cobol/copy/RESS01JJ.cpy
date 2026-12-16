      * ==================================================================
      * COPYBOOK : RESS01JJ - APAC STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS01JJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(12).
           05  RESS-STATUS-CODE           PIC X(3).
           05  RESS-VOYAGE-REF            PIC X(16).
           05  RESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESS-PORT-OF-LOADING       PIC X(5).
           05  RESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESS-COUNTRY-CODE          PIC X(2).
           05  RESS-INSURED-NAME          PIC X(60).
           05  RESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESS-BROKER-REF            PIC X(14).
           05  RESS-FILLER          PIC X(23).
