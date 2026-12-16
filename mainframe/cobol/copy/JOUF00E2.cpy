      * ==================================================================
      * COPYBOOK : JOUF00E2 - FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF00E2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(10).
           05  JOUF-CREATED-BY            PIC X(12).
           05  JOUF-APPROVED-FLAG         PIC X.
           05  JOUF-EFFECTIVE-DATE        PIC 9(8).
           05  JOUF-EFFECTIVE-DATE-R REDEFINES JOUF-EFFECTIVE-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-VESSEL-NAME           PIC X(40).
           05  JOUF-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUF-TREATY-REF            PIC X(12).
           05  JOUF-SETTLEMENT-DATE       PIC 9(8).
           05  JOUF-SETTLEMENT-DATE-R REDEFINES JOUF-SETTLEMENT-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-UPDATED-TS            PIC X(26).
           05  JOUF-INSURED-NAME          PIC X(60).
           05  JOUF-FILLER          PIC X(18).
