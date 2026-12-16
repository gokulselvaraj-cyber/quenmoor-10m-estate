      * ==================================================================
      * COPYBOOK : ACCH006A - HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH006A.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-INSURED-NAME          PIC X(60).
           05  ACCH-VESSEL-NAME           PIC X(40).
           05  ACCH-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCH-VOYAGE-REF            PIC X(16).
           05  ACCH-EXPIRY-DATE           PIC 9(8).
           05  ACCH-EXPIRY-DATE-R REDEFINES ACCH-EXPIRY-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-REMARKS               PIC X(120).
           05  ACCH-CONTACT-EMAIL         PIC X(80).
           05  ACCH-FILLER          PIC X(26).
