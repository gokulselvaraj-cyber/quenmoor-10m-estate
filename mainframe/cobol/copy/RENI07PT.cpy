      * ==================================================================
      * COPYBOOK : RENI07PT - IBERIA1INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI07PT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(16).
           05  RENI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-PORT-OF-LOADING       PIC X(5).
           05  RENI-TREATY-REF            PIC X(12).
           05  RENI-PORT-OF-DISCHARGE     PIC X(5).
           05  RENI-EXPIRY-DATE           PIC 9(8).
           05  RENI-EXPIRY-DATE-R REDEFINES RENI-EXPIRY-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-LIEN-FLAG             PIC X.
           05  RENI-CANCELLED-FLAG        PIC X.
           05  RENI-APPROVED-FLAG         PIC X.
           05  RENI-CREATED-TS            PIC X(26).
           05  RENI-FILLER          PIC X(33).
