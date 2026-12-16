      * ==================================================================
      * COPYBOOK : LEDT01EP - APAC TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT01EP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(10).
           05  LEDT-UPDATED-TS            PIC X(26).
           05  LEDT-PRIORITY              PIC S9(9) COMP.
           05  LEDT-BROKER-REF            PIC X(14).
           05  LEDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDT-PORT-OF-LOADING       PIC X(5).
           05  LEDT-TREATY-REF            PIC X(12).
           05  LEDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDT-APPROVED-FLAG         PIC X.
           05  LEDT-CREATED-TS            PIC X(26).
           05  LEDT-REMARKS               PIC X(120).
           05  LEDT-FILLER          PIC X(17).
