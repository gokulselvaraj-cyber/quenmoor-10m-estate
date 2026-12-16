      * ==================================================================
      * COPYBOOK : SURL05NS - APAC1LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL05NS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(10).
           05  SURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURL-VESSEL-NAME           PIC X(40).
           05  SURL-LIEN-FLAG             PIC X.
           05  SURL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURL-CREATED-BY            PIC X(12).
           05  SURL-PRIORITY              PIC S9(9) COMP.
           05  SURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURL-PORT-OF-DISCHARGE     PIC X(5).
           05  SURL-FILLER          PIC X(32).
