      * ==================================================================
      * COPYBOOK : COML04GI - LEVANT LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML04GI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(16).
           05  COML-TREATY-REF            PIC X(12).
           05  COML-EXPIRY-DATE           PIC 9(8).
           05  COML-EXPIRY-DATE-R REDEFINES COML-EXPIRY-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-SETTLEMENT-DATE       PIC 9(8).
           05  COML-SETTLEMENT-DATE-R REDEFINES COML-SETTLEMENT-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-CREATED-TS            PIC X(26).
           05  COML-LIEN-FLAG             PIC X.
           05  COML-VESSEL-NAME           PIC X(40).
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-CONTACT-EMAIL         PIC X(80).
           05  COML-REMARKS               PIC X(120).
           05  COML-FILLER          PIC X(34).
