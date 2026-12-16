      * ==================================================================
      * COPYBOOK : RECT01IZ - APAC TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT01IZ.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(10).
           05  RECT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECT-REMARKS               PIC X(120).
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-TREATY-REF            PIC X(12).
           05  RECT-BROKER-REF            PIC X(14).
           05  RECT-VOYAGE-REF            PIC X(16).
           05  RECT-PORT-OF-LOADING       PIC X(5).
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-FILLER          PIC X(27).
