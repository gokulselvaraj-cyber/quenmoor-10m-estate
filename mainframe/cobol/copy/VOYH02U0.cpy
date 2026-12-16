      * ==================================================================
      * COPYBOOK : VOYH02U0 - IBERIA HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH02U0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(16).
           05  VOYH-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYH-TREATY-REF            PIC X(12).
           05  VOYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYH-PRIORITY              PIC S9(9) COMP.
           05  VOYH-VESSEL-NAME           PIC X(40).
           05  VOYH-SETTLEMENT-DATE       PIC 9(8).
           05  VOYH-SETTLEMENT-DATE-R REDEFINES VOYH-SETTLEMENT-DATE.
               10  VOYH-YYYY  PIC 9(4).
               10  VOYH-MM    PIC 99.
               10  VOYH-DD    PIC 99.
           05  VOYH-REMARKS               PIC X(120).
           05  VOYH-STATUS-CODE           PIC X(3).
           05  VOYH-FILLER          PIC X(16).
