      * ==================================================================
      * COPYBOOK : ACCS05VA - APAC1STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS05VA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(16).
           05  ACCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCS-PERIL-CODE            PIC X(4).
           05  ACCS-VESSEL-NAME           PIC X(40).
           05  ACCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCS-UPDATED-TS            PIC X(26).
           05  ACCS-COUNTRY-CODE          PIC X(2).
           05  ACCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCS-FILLER          PIC X(38).
