      * ==================================================================
      * COPYBOOK : SALB03WL - BALTIC BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB03WL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(12).
           05  SALB-EFFECTIVE-DATE        PIC 9(8).
           05  SALB-EFFECTIVE-DATE-R REDEFINES SALB-EFFECTIVE-DATE.
               10  SALB-YYYY  PIC 9(4).
               10  SALB-MM    PIC 99.
               10  SALB-DD    PIC 99.
           05  SALB-PORT-OF-LOADING       PIC X(5).
           05  SALB-APPROVED-FLAG         PIC X.
           05  SALB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALB-VESSEL-NAME           PIC X(40).
           05  SALB-REMARKS               PIC X(120).
           05  SALB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALB-PORT-OF-DISCHARGE     PIC X(5).
           05  SALB-PERIL-CODE            PIC X(4).
           05  SALB-FILLER          PIC X(37).
