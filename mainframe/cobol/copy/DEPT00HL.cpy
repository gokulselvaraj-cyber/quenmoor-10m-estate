      * ==================================================================
      * COPYBOOK : DEPT00HL - TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT00HL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(16).
           05  DEPT-CURRENCY-CODE         PIC X(3).
           05  DEPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPT-LINE-COUNT            PIC S9(9) COMP.
           05  DEPT-SURVEYOR-REF          PIC X(12).
           05  DEPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-CREATED-TS            PIC X(26).
           05  DEPT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPT-UPDATED-TS            PIC X(26).
           05  DEPT-FILLER          PIC X(25).
