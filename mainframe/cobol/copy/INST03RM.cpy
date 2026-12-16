      * ==================================================================
      * COPYBOOK : INST03RM - GULF TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST03RM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-EFFECTIVE-DATE        PIC 9(8).
           05  INST-EFFECTIVE-DATE-R REDEFINES INST-EFFECTIVE-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-PORT-OF-LOADING       PIC X(5).
           05  INST-CREATED-TS            PIC X(26).
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-FILLER          PIC X(26).
