      * ==================================================================
      * COPYBOOK : CANO031I - IBERIA OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO031I.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(16).
           05  CANO-PERIL-CODE            PIC X(4).
           05  CANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANO-CREATED-TS            PIC X(26).
           05  CANO-VESSEL-NAME           PIC X(40).
           05  CANO-STATUS-CODE           PIC X(3).
           05  CANO-TREATY-REF            PIC X(12).
           05  CANO-CANCELLED-FLAG        PIC X.
           05  CANO-EXPIRY-DATE           PIC 9(8).
           05  CANO-EXPIRY-DATE-R REDEFINES CANO-EXPIRY-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-APPROVED-FLAG         PIC X.
           05  CANO-FILLER          PIC X(22).
