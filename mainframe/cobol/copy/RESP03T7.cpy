      * ==================================================================
      * COPYBOOK : RESP03T7 - GULF PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP03T7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(16).
           05  RESP-CARGO-CLASS           PIC X(4).
           05  RESP-STATUS-CODE           PIC X(3).
           05  RESP-REMARKS               PIC X(120).
           05  RESP-PORT-OF-LOADING       PIC X(5).
           05  RESP-INSURED-NAME          PIC X(60).
           05  RESP-APPROVED-FLAG         PIC X.
           05  RESP-VESSEL-NAME           PIC X(40).
           05  RESP-FILLER          PIC X(35).
