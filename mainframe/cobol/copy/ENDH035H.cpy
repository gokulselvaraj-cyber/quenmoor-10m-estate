      * ==================================================================
      * COPYBOOK : ENDH035H - IBERIA HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH035H.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(12).
           05  ENDH-BROKER-REF            PIC X(14).
           05  ENDH-PORT-OF-LOADING       PIC X(5).
           05  ENDH-EXPIRY-DATE           PIC 9(8).
           05  ENDH-EXPIRY-DATE-R REDEFINES ENDH-EXPIRY-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-CREATED-TS            PIC X(26).
           05  ENDH-QUANTITY              PIC S9(9) COMP.
           05  ENDH-VESSEL-NAME           PIC X(40).
           05  ENDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
