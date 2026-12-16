      * ==================================================================
      * COPYBOOK : RECP03RK - GULF PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP03RK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(10).
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-CURRENCY-CODE         PIC X(3).
           05  RECP-TREATY-REF            PIC X(12).
           05  RECP-LINE-COUNT            PIC S9(9) COMP.
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-PERIL-CODE            PIC X(4).
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-BROKER-REF            PIC X(14).
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-FILLER          PIC X(24).
