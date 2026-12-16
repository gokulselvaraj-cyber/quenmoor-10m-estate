      * ==================================================================
      * COPYBOOK : RECP047N - BALTIC PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP047N.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(10).
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-SETTLEMENT-DATE       PIC 9(8).
           05  RECP-SETTLEMENT-DATE-R REDEFINES RECP-SETTLEMENT-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-STATUS-CODE           PIC X(3).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-PORT-OF-DISCHARGE     PIC X(5).
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-FILLER          PIC X(27).
