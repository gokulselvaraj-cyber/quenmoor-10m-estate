      * ==================================================================
      * COPYBOOK : SALB01OL - AMER BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB01OL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(16).
           05  SALB-CREATED-BY            PIC X(12).
           05  SALB-VOYAGE-REF            PIC X(16).
           05  SALB-COUNTRY-CODE          PIC X(2).
           05  SALB-CREATED-TS            PIC X(26).
           05  SALB-TREATY-REF            PIC X(12).
           05  SALB-LIEN-FLAG             PIC X.
           05  SALB-PRIORITY              PIC S9(9) COMP.
           05  SALB-FILLER          PIC X(37).
