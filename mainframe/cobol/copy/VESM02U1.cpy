      * ==================================================================
      * COPYBOOK : VESM02U1 - IBERIA MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM02U1.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(10).
           05  VESM-UPDATED-TS            PIC X(26).
           05  VESM-APPROVED-FLAG         PIC X.
           05  VESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESM-PERIL-CODE            PIC X(4).
           05  VESM-EXPIRY-DATE           PIC 9(8).
           05  VESM-EXPIRY-DATE-R REDEFINES VESM-EXPIRY-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-VOYAGE-REF            PIC X(16).
           05  VESM-TREATY-REF            PIC X(12).
           05  VESM-FILLER          PIC X(17).
