      * ==================================================================
      * COPYBOOK : AUDO06A8 - AMER1OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO06A8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(16).
           05  AUDO-LINE-COUNT            PIC S9(9) COMP.
           05  AUDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDO-VOYAGE-REF            PIC X(16).
           05  AUDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDO-LIEN-FLAG             PIC X.
           05  AUDO-INSURED-NAME          PIC X(60).
           05  AUDO-CREATED-TS            PIC X(26).
           05  AUDO-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDO-FILLER          PIC X(24).
