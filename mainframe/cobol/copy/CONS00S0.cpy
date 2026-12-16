      * ==================================================================
      * COPYBOOK : CONS00S0 - EMEA STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS00S0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-INSURED-NAME          PIC X(60).
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-VESSEL-NAME           PIC X(40).
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-FILLER          PIC X(16).
