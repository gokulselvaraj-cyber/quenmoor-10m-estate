      * ==================================================================
      * COPYBOOK : RESP07P7 - IBERIA1PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP07P7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(16).
           05  RESP-VESSEL-NAME           PIC X(40).
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-PERIL-CODE            PIC X(4).
           05  RESP-LINE-COUNT            PIC S9(9) COMP.
           05  RESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESP-BROKER-REF            PIC X(14).
           05  RESP-INSURED-NAME          PIC X(60).
           05  RESP-FILLER          PIC X(35).
