      * ==================================================================
      * COPYBOOK : PREO06EH - AMER1OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO06EH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(12).
           05  PREO-CREATED-TS            PIC X(26).
           05  PREO-VOYAGE-REF            PIC X(16).
           05  PREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREO-UPDATED-TS            PIC X(26).
           05  PREO-STATUS-CODE           PIC X(3).
           05  PREO-LINE-COUNT            PIC S9(9) COMP.
           05  PREO-VESSEL-NAME           PIC X(40).
           05  PREO-PERIL-CODE            PIC X(4).
           05  PREO-FILLER          PIC X(33).
