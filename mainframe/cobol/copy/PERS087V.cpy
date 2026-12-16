      * ==================================================================
      * COPYBOOK : PERS087V - GULF1STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS087V.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(16).
           05  PERS-PORT-OF-DISCHARGE     PIC X(5).
           05  PERS-CURRENCY-CODE         PIC X(3).
           05  PERS-CANCELLED-FLAG        PIC X.
           05  PERS-CARGO-CLASS           PIC X(4).
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-APPROVED-FLAG         PIC X.
           05  PERS-PORT-OF-LOADING       PIC X(5).
           05  PERS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERS-CREATED-BY            PIC X(12).
           05  PERS-INSURED-NAME          PIC X(60).
           05  PERS-FILLER          PIC X(35).
