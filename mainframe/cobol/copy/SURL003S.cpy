      * ==================================================================
      * COPYBOOK : SURL003S - LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL003S.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(10).
           05  SURL-APPROVED-FLAG         PIC X.
           05  SURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURL-SURVEYOR-REF          PIC X(12).
           05  SURL-VESSEL-NAME           PIC X(40).
           05  SURL-VOYAGE-REF            PIC X(16).
           05  SURL-REMARKS               PIC X(120).
           05  SURL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURL-FILLER          PIC X(32).
