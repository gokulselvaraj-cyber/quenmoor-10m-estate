      * ==================================================================
      * COPYBOOK : ADJL06BQ - AMER1LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL06BQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(16).
           05  ADJL-VOYAGE-REF            PIC X(16).
           05  ADJL-APPROVED-FLAG         PIC X.
           05  ADJL-CREATED-TS            PIC X(26).
           05  ADJL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJL-COUNTRY-CODE          PIC X(2).
           05  ADJL-CREATED-BY            PIC X(12).
           05  ADJL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJL-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJL-VESSEL-NAME           PIC X(40).
           05  ADJL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJL-FILLER          PIC X(30).
