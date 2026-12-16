      * ==================================================================
      * COPYBOOK : EXCT06ZD - NORDIC1TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT06ZD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCT-REMARKS               PIC X(120).
           05  EXCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-LINE-COUNT            PIC S9(9) COMP.
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-BROKER-REF            PIC X(14).
           05  EXCT-COUNTRY-CODE          PIC X(2).
           05  EXCT-FILLER          PIC X(17).
