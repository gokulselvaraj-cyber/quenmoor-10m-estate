      * ==================================================================
      * COPYBOOK : CONM057M - EMEA1MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM057M.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-EXPIRY-DATE           PIC 9(8).
           05  CONM-EXPIRY-DATE-R REDEFINES CONM-EXPIRY-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-VESSEL-NAME           PIC X(40).
           05  CONM-APPROVED-FLAG         PIC X.
           05  CONM-CREATED-BY            PIC X(12).
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-INSURED-NAME          PIC X(60).
           05  CONM-TREATY-REF            PIC X(12).
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(26).
