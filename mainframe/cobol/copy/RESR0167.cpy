      * ==================================================================
      * COPYBOOK : RESR0167 - APAC REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR0167.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(10).
           05  RESR-APPROVED-FLAG         PIC X.
           05  RESR-LIEN-FLAG             PIC X.
           05  RESR-INSURED-NAME          PIC X(60).
           05  RESR-CANCELLED-FLAG        PIC X.
           05  RESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESR-VOYAGE-REF            PIC X(16).
           05  RESR-CURRENCY-CODE         PIC X(3).
           05  RESR-FILLER          PIC X(23).
