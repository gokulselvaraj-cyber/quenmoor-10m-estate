      * ==================================================================
      * COPYBOOK : RECP05ZK - APAC1PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP05ZK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(10).
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-QUANTITY              PIC S9(9) COMP.
           05  RECP-EXPIRY-DATE           PIC 9(8).
           05  RECP-EXPIRY-DATE-R REDEFINES RECP-EXPIRY-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-PORT-OF-DISCHARGE     PIC X(5).
           05  RECP-PRIORITY              PIC S9(9) COMP.
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-FILLER          PIC X(24).
