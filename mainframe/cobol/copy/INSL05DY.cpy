      * ==================================================================
      * COPYBOOK : INSL05DY - EMEA1LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL05DY.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-PERIL-CODE            PIC X(4).
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-FILLER          PIC X(38).
