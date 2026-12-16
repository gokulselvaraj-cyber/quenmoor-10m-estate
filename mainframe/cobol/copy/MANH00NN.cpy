      * ==================================================================
      * COPYBOOK : MANH00NN - EMEA HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH00NN.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(12).
           05  MANH-LINE-COUNT            PIC S9(9) COMP.
           05  MANH-CURRENCY-CODE         PIC X(3).
           05  MANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANH-CREATED-TS            PIC X(26).
           05  MANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANH-PERIL-CODE            PIC X(4).
           05  MANH-REMARKS               PIC X(120).
           05  MANH-INSURED-NAME          PIC X(60).
           05  MANH-APPROVED-FLAG         PIC X.
           05  MANH-PORT-OF-DISCHARGE     PIC X(5).
           05  MANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANH-FILLER          PIC X(27).
