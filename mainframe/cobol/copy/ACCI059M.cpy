      * ==================================================================
      * COPYBOOK : ACCI059M - EMEA1INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI059M.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCI-CREATED-TS            PIC X(26).
           05  ACCI-TREATY-REF            PIC X(12).
           05  ACCI-VOYAGE-REF            PIC X(16).
           05  ACCI-LIEN-FLAG             PIC X.
           05  ACCI-CURRENCY-CODE         PIC X(3).
           05  ACCI-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCI-QUANTITY              PIC S9(9) COMP.
           05  ACCI-FILLER          PIC X(26).
