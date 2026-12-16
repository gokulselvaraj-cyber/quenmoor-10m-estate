      * ==================================================================
      * COPYBOOK : CONH0530 - EMEA1HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH0530.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(16).
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-REMARKS               PIC X(120).
           05  CONH-CURRENCY-CODE         PIC X(3).
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-FILLER          PIC X(28).
