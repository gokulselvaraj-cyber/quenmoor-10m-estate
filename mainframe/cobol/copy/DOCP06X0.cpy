      * ==================================================================
      * COPYBOOK : DOCP06X0 - NORDIC1PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP06X0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(16).
           05  DOCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCP-STATUS-CODE           PIC X(3).
           05  DOCP-LIEN-FLAG             PIC X.
           05  DOCP-VESSEL-NAME           PIC X(40).
           05  DOCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCP-CANCELLED-FLAG        PIC X.
           05  DOCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCP-VOYAGE-REF            PIC X(16).
           05  DOCP-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCP-EXPIRY-DATE           PIC 9(8).
           05  DOCP-EXPIRY-DATE-R REDEFINES DOCP-EXPIRY-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-FILLER          PIC X(28).
