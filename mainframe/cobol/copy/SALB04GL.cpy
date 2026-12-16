      * ==================================================================
      * COPYBOOK : SALB04GL - LEVANT BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB04GL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(16).
           05  SALB-LINE-COUNT            PIC S9(9) COMP.
           05  SALB-CREATED-BY            PIC X(12).
           05  SALB-PERIL-CODE            PIC X(4).
           05  SALB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALB-PRIORITY              PIC S9(9) COMP.
           05  SALB-PORT-OF-LOADING       PIC X(5).
           05  SALB-VESSEL-NAME           PIC X(40).
           05  SALB-REMARKS               PIC X(120).
           05  SALB-FILLER          PIC X(37).
