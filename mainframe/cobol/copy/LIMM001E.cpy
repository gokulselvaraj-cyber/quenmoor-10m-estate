      * ==================================================================
      * COPYBOOK : LIMM001E - MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM001E.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(10).
           05  LIMM-PORT-OF-LOADING       PIC X(5).
           05  LIMM-BROKER-REF            PIC X(14).
           05  LIMM-TREATY-REF            PIC X(12).
           05  LIMM-REMARKS               PIC X(120).
           05  LIMM-COUNTRY-CODE          PIC X(2).
           05  LIMM-CANCELLED-FLAG        PIC X.
           05  LIMM-UPDATED-TS            PIC X(26).
           05  LIMM-INSURED-NAME          PIC X(60).
           05  LIMM-VESSEL-NAME           PIC X(40).
           05  LIMM-EFFECTIVE-DATE        PIC 9(8).
           05  LIMM-EFFECTIVE-DATE-R REDEFINES LIMM-EFFECTIVE-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-FILLER          PIC X(18).
