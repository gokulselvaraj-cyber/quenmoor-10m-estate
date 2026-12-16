      * ==================================================================
      * COPYBOOK : SALH01V9 - AMER HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH01V9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(12).
           05  SALH-PORT-OF-LOADING       PIC X(5).
           05  SALH-LINE-COUNT            PIC S9(9) COMP.
           05  SALH-VESSEL-NAME           PIC X(40).
           05  SALH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALH-PRIORITY              PIC S9(9) COMP.
           05  SALH-COUNTRY-CODE          PIC X(2).
           05  SALH-BROKER-REF            PIC X(14).
           05  SALH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALH-PORT-OF-DISCHARGE     PIC X(5).
           05  SALH-FILLER          PIC X(37).
