      * ==================================================================
      * COPYBOOK : CERH07BZ - IBERIA1HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH07BZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(16).
           05  CERH-TREATY-REF            PIC X(12).
           05  CERH-CONTACT-EMAIL         PIC X(80).
           05  CERH-LINE-COUNT            PIC S9(9) COMP.
           05  CERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERH-LIEN-FLAG             PIC X.
           05  CERH-STATUS-CODE           PIC X(3).
           05  CERH-UPDATED-TS            PIC X(26).
           05  CERH-PORT-OF-LOADING       PIC X(5).
           05  CERH-CURRENCY-CODE         PIC X(3).
           05  CERH-FILLER          PIC X(39).
