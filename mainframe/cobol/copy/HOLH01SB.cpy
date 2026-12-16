      * ==================================================================
      * COPYBOOK : HOLH01SB - AMER HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH01SB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(12).
           05  HOLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLH-INSURED-NAME          PIC X(60).
           05  HOLH-BROKER-REF            PIC X(14).
           05  HOLH-APPROVED-FLAG         PIC X.
           05  HOLH-PERIL-CODE            PIC X(4).
           05  HOLH-QUANTITY              PIC S9(9) COMP.
           05  HOLH-LINE-COUNT            PIC S9(9) COMP.
           05  HOLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLH-FILLER          PIC X(27).
