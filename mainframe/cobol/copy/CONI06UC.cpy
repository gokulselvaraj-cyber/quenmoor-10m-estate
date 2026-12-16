      * ==================================================================
      * COPYBOOK : CONI06UC - NORDIC1INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI06UC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(12).
           05  CONI-PORT-OF-DISCHARGE     PIC X(5).
           05  CONI-PRIORITY              PIC S9(9) COMP.
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-TREATY-REF            PIC X(12).
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-UPDATED-TS            PIC X(26).
           05  CONI-REMARKS               PIC X(120).
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-FILLER          PIC X(28).
