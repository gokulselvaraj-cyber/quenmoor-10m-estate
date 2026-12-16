      * ==================================================================
      * COPYBOOK : AUDB03EW - GULF BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB03EW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(16).
           05  AUDB-QUANTITY              PIC S9(9) COMP.
           05  AUDB-PORT-OF-LOADING       PIC X(5).
           05  AUDB-VOYAGE-REF            PIC X(16).
           05  AUDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDB-CURRENCY-CODE         PIC X(3).
           05  AUDB-STATUS-CODE           PIC X(3).
           05  AUDB-CANCELLED-FLAG        PIC X.
           05  AUDB-FILLER          PIC X(24).
