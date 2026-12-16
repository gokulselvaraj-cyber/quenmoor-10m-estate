      * ==================================================================
      * COPYBOOK : CANO01XI - AMER OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO01XI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(12).
           05  CANO-LIEN-FLAG             PIC X.
           05  CANO-CANCELLED-FLAG        PIC X.
           05  CANO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANO-CREATED-BY            PIC X(12).
           05  CANO-PORT-OF-LOADING       PIC X(5).
           05  CANO-PERIL-CODE            PIC X(4).
           05  CANO-STATUS-CODE           PIC X(3).
           05  CANO-FILLER          PIC X(22).
