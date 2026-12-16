      * ==================================================================
      * COPYBOOK : DEPT03TL - GULF TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT03TL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(16).
           05  DEPT-BROKER-REF            PIC X(14).
           05  DEPT-PRIORITY              PIC S9(9) COMP.
           05  DEPT-VESSEL-NAME           PIC X(40).
           05  DEPT-QUANTITY              PIC S9(9) COMP.
           05  DEPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPT-CONTACT-EMAIL         PIC X(80).
           05  DEPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-VOYAGE-REF            PIC X(16).
           05  DEPT-FILLER          PIC X(25).
