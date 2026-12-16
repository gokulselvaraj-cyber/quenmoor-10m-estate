      * ==================================================================
      * COPYBOOK : RECP01FN - APAC PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP01FN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(10).
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-TREATY-REF            PIC X(12).
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-EXPIRY-DATE           PIC 9(8).
           05  RECP-EXPIRY-DATE-R REDEFINES RECP-EXPIRY-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-INSURED-NAME          PIC X(60).
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECP-FILLER          PIC X(27).
