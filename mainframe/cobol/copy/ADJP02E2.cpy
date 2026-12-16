      * ==================================================================
      * COPYBOOK : ADJP02E2 - NORDIC PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP02E2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(12).
           05  ADJP-LIEN-FLAG             PIC X.
           05  ADJP-PORT-OF-LOADING       PIC X(5).
           05  ADJP-CANCELLED-FLAG        PIC X.
           05  ADJP-LINE-COUNT            PIC S9(9) COMP.
           05  ADJP-REMARKS               PIC X(120).
           05  ADJP-CREATED-TS            PIC X(26).
           05  ADJP-TREATY-REF            PIC X(12).
           05  ADJP-PRIORITY              PIC S9(9) COMP.
           05  ADJP-EXPIRY-DATE           PIC 9(8).
           05  ADJP-EXPIRY-DATE-R REDEFINES ADJP-EXPIRY-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-PERIL-CODE            PIC X(4).
           05  ADJP-FILLER          PIC X(18).
