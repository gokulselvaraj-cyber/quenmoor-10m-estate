      * ==================================================================
      * COPYBOOK : RECP07NK - IBERIA1PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP07NK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(12).
           05  RECP-EFFECTIVE-DATE        PIC 9(8).
           05  RECP-EFFECTIVE-DATE-R REDEFINES RECP-EFFECTIVE-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECP-STATUS-CODE           PIC X(3).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-FILLER          PIC X(24).
