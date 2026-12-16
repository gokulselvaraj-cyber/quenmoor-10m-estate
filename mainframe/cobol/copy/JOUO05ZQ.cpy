      * ==================================================================
      * COPYBOOK : JOUO05ZQ - APAC1OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO05ZQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(16).
           05  JOUO-APPROVED-FLAG         PIC X.
           05  JOUO-LINE-COUNT            PIC S9(9) COMP.
           05  JOUO-LIEN-FLAG             PIC X.
           05  JOUO-INSURED-NAME          PIC X(60).
           05  JOUO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUO-CREATED-TS            PIC X(26).
           05  JOUO-STATUS-CODE           PIC X(3).
           05  JOUO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUO-TREATY-REF            PIC X(12).
           05  JOUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUO-FILLER          PIC X(30).
