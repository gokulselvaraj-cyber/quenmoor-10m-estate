      * ==================================================================
      * COPYBOOK : CLAI02VD - IBERIA INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI02VD.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-STATUS-CODE           PIC X(3).
           05  CLAI-VESSEL-NAME           PIC X(40).
           05  CLAI-TREATY-REF            PIC X(12).
           05  CLAI-CANCELLED-FLAG        PIC X.
           05  CLAI-EXPIRY-DATE           PIC 9(8).
           05  CLAI-EXPIRY-DATE-R REDEFINES CLAI-EXPIRY-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-LINE-COUNT            PIC S9(9) COMP.
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-EFFECTIVE-DATE        PIC 9(8).
           05  CLAI-EFFECTIVE-DATE-R REDEFINES CLAI-EFFECTIVE-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-APPROVED-FLAG         PIC X.
           05  CLAI-CREATED-TS            PIC X(26).
           05  CLAI-FILLER          PIC X(17).
