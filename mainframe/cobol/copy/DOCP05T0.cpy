      * ==================================================================
      * COPYBOOK : DOCP05T0 - APAC1PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP05T0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(16).
           05  DOCP-TREATY-REF            PIC X(12).
           05  DOCP-LINE-COUNT            PIC S9(9) COMP.
           05  DOCP-PORT-OF-LOADING       PIC X(5).
           05  DOCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCP-LIEN-FLAG             PIC X.
           05  DOCP-EXPIRY-DATE           PIC 9(8).
           05  DOCP-EXPIRY-DATE-R REDEFINES DOCP-EXPIRY-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-APPROVED-FLAG         PIC X.
           05  DOCP-CANCELLED-FLAG        PIC X.
           05  DOCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCP-FILLER          PIC X(28).
