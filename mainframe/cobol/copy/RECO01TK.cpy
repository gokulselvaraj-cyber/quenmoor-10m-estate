      * ==================================================================
      * COPYBOOK : RECO01TK - AMER OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO01TK.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(10).
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-VOYAGE-REF            PIC X(16).
           05  RECO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECO-EFFECTIVE-DATE        PIC 9(8).
           05  RECO-EFFECTIVE-DATE-R REDEFINES RECO-EFFECTIVE-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-CREATED-TS            PIC X(26).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-PRIORITY              PIC S9(9) COMP.
           05  RECO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECO-TREATY-REF            PIC X(12).
           05  RECO-STATUS-CODE           PIC X(3).
           05  RECO-UPDATED-TS            PIC X(26).
           05  RECO-FILLER          PIC X(24).
