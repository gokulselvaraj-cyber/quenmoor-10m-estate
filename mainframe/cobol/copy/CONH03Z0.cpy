      * ==================================================================
      * COPYBOOK : CONH03Z0 - BALTIC HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH03Z0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-PORT-OF-LOADING       PIC X(5).
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-COUNTRY-CODE          PIC X(2).
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONH-FILLER          PIC X(28).
