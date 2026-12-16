      * ==================================================================
      * COPYBOOK : STAO040X - BALTIC OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO040X.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(16).
           05  STAO-PORT-OF-LOADING       PIC X(5).
           05  STAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAO-CURRENCY-CODE         PIC X(3).
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-COUNTRY-CODE          PIC X(2).
           05  STAO-LIEN-FLAG             PIC X.
           05  STAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAO-INSURED-NAME          PIC X(60).
           05  STAO-BROKER-REF            PIC X(14).
           05  STAO-FILLER          PIC X(25).
