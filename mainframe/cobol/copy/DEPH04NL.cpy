      * ==================================================================
      * COPYBOOK : DEPH04NL - LEVANT HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH04NL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(10).
           05  DEPH-UPDATED-TS            PIC X(26).
           05  DEPH-BROKER-REF            PIC X(14).
           05  DEPH-APPROVED-FLAG         PIC X.
           05  DEPH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPH-VOYAGE-REF            PIC X(16).
           05  DEPH-INSURED-NAME          PIC X(60).
           05  DEPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPH-FILLER          PIC X(25).
