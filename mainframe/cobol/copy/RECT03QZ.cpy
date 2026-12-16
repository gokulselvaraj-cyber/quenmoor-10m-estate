      * ==================================================================
      * COPYBOOK : RECT03QZ - GULF TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT03QZ.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-LIEN-FLAG             PIC X.
           05  RECT-CREATED-TS            PIC X(26).
           05  RECT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECT-QUANTITY              PIC S9(9) COMP.
           05  RECT-UPDATED-TS            PIC X(26).
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-VOYAGE-REF            PIC X(16).
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-PORT-OF-DISCHARGE     PIC X(5).
           05  RECT-FILLER          PIC X(27).
