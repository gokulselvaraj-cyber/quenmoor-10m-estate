      * ==================================================================
      * COPYBOOK : INCS00Q1 - EMEA STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS00Q1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(10).
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCS-PORT-OF-DISCHARGE     PIC X(5).
           05  INCS-PORT-OF-LOADING       PIC X(5).
           05  INCS-CARGO-CLASS           PIC X(4).
           05  INCS-SURVEYOR-REF          PIC X(12).
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCS-FILLER          PIC X(17).
