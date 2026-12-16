      * ==================================================================
      * COPYBOOK : AUDF03GK - GULF FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF03GK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-LIEN-FLAG             PIC X.
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDF-CREATED-TS            PIC X(26).
           05  AUDF-VOYAGE-REF            PIC X(16).
           05  AUDF-QUANTITY              PIC S9(9) COMP.
           05  AUDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDF-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-FILLER          PIC X(36).
