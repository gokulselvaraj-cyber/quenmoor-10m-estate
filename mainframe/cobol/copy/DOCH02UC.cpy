      * ==================================================================
      * COPYBOOK : DOCH02UC - IBERIA HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH02UC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(12).
           05  DOCH-CREATED-TS            PIC X(26).
           05  DOCH-EXPIRY-DATE           PIC 9(8).
           05  DOCH-EXPIRY-DATE-R REDEFINES DOCH-EXPIRY-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-APPROVED-FLAG         PIC X.
           05  DOCH-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCH-VOYAGE-REF            PIC X(16).
           05  DOCH-REMARKS               PIC X(120).
           05  DOCH-INSURED-NAME          PIC X(60).
           05  DOCH-CONTACT-EMAIL         PIC X(80).
           05  DOCH-TREATY-REF            PIC X(12).
           05  DOCH-FILLER          PIC X(28).
