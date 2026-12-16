      * ==================================================================
      * COPYBOOK : SALL023L - AMER LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL023L.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(10).
           05  SALL-CANCELLED-FLAG        PIC X.
           05  SALL-CREATED-BY            PIC X(12).
           05  SALL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALL-QUANTITY              PIC S9(9) COMP.
           05  SALL-VOYAGE-REF            PIC X(16).
           05  SALL-APPROVED-FLAG         PIC X.
           05  SALL-PERIL-CODE            PIC X(4).
           05  SALL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALL-PRIORITY              PIC S9(9) COMP.
           05  SALL-REMARKS               PIC X(120).
           05  SALL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALL-FILLER          PIC X(25).
