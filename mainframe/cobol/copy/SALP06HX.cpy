      * ==================================================================
      * COPYBOOK : SALP06HX - AMER1PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP06HX.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(16).
           05  SALP-BROKER-REF            PIC X(14).
           05  SALP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALP-REMARKS               PIC X(120).
           05  SALP-UPDATED-TS            PIC X(26).
           05  SALP-PORT-OF-DISCHARGE     PIC X(5).
           05  SALP-APPROVED-FLAG         PIC X.
           05  SALP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALP-QUANTITY              PIC S9(9) COMP.
           05  SALP-FILLER          PIC X(37).
