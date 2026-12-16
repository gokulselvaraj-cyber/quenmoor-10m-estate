      * ==================================================================
      * COPYBOOK : MANH03ZN - BALTIC HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH03ZN.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(12).
           05  MANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANH-CURRENCY-CODE         PIC X(3).
           05  MANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANH-CREATED-BY            PIC X(12).
           05  MANH-VESSEL-NAME           PIC X(40).
           05  MANH-CANCELLED-FLAG        PIC X.
           05  MANH-APPROVED-FLAG         PIC X.
           05  MANH-FILLER          PIC X(27).
