      * ==================================================================
      * COPYBOOK : SLII0265 - AMER INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII0265.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(10).
           05  SLII-APPROVED-FLAG         PIC X.
           05  SLII-CANCELLED-FLAG        PIC X.
           05  SLII-COUNTRY-CODE          PIC X(2).
           05  SLII-VESSEL-NAME           PIC X(40).
           05  SLII-CREATED-TS            PIC X(26).
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-SURVEYOR-REF          PIC X(12).
           05  SLII-SETTLEMENT-DATE       PIC 9(8).
           05  SLII-SETTLEMENT-DATE-R REDEFINES SLII-SETTLEMENT-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-TREATY-REF            PIC X(12).
           05  SLII-INSURED-NAME          PIC X(60).
           05  SLII-PORT-OF-DISCHARGE     PIC X(5).
           05  SLII-PORT-OF-LOADING       PIC X(5).
           05  SLII-FILLER          PIC X(21).
