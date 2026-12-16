      * ==================================================================
      * COPYBOOK : POLT083O - GULF1TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT083O.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(10).
           05  POLT-CREATED-TS            PIC X(26).
           05  POLT-LINE-COUNT            PIC S9(9) COMP.
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-SETTLEMENT-DATE       PIC 9(8).
           05  POLT-SETTLEMENT-DATE-R REDEFINES POLT-SETTLEMENT-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-PRIORITY              PIC S9(9) COMP.
           05  POLT-CURRENCY-CODE         PIC X(3).
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-VOYAGE-REF            PIC X(16).
           05  POLT-STATUS-CODE           PIC X(3).
           05  POLT-FILLER          PIC X(28).
