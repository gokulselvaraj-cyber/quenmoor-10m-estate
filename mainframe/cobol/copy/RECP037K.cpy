      * ==================================================================
      * COPYBOOK : RECP037K - IBERIA PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP037K.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-COUNTRY-CODE          PIC X(2).
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-QUANTITY              PIC S9(9) COMP.
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECP-STATUS-CODE           PIC X(3).
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-PORT-OF-LOADING       PIC X(5).
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-FILLER          PIC X(24).
