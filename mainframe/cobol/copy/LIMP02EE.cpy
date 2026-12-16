      * ==================================================================
      * COPYBOOK : LIMP02EE - NORDIC PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP02EE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(16).
           05  LIMP-CURRENCY-CODE         PIC X(3).
           05  LIMP-CANCELLED-FLAG        PIC X.
           05  LIMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMP-CREATED-BY            PIC X(12).
           05  LIMP-PORT-OF-LOADING       PIC X(5).
           05  LIMP-INSURED-NAME          PIC X(60).
           05  LIMP-VOYAGE-REF            PIC X(16).
           05  LIMP-PERIL-CODE            PIC X(4).
           05  LIMP-FILLER          PIC X(30).
