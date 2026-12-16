      * ==================================================================
      * COPYBOOK : INSP05CA - EMEA1PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP05CA.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-PORT-OF-DISCHARGE     PIC X(5).
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-EXPIRY-DATE           PIC 9(8).
           05  INSP-EXPIRY-DATE-R REDEFINES INSP-EXPIRY-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-FILLER          PIC X(26).
