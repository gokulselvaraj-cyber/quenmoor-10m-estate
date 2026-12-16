      * ==================================================================
      * COPYBOOK : MANH017N - APAC HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH017N.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(12).
           05  MANH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANH-PORT-OF-DISCHARGE     PIC X(5).
           05  MANH-REMARKS               PIC X(120).
           05  MANH-CREATED-TS            PIC X(26).
           05  MANH-TREATY-REF            PIC X(12).
           05  MANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANH-CANCELLED-FLAG        PIC X.
           05  MANH-VOYAGE-REF            PIC X(16).
           05  MANH-LINE-COUNT            PIC S9(9) COMP.
           05  MANH-CONTACT-EMAIL         PIC X(80).
           05  MANH-FILLER          PIC X(27).
