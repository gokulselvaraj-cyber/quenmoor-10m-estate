      * ==================================================================
      * COPYBOOK : PORH06MQ - AMER1HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH06MQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(16).
           05  PORH-INSURED-NAME          PIC X(60).
           05  PORH-LINE-COUNT            PIC S9(9) COMP.
           05  PORH-CREATED-BY            PIC X(12).
           05  PORH-SURVEYOR-REF          PIC X(12).
           05  PORH-BROKER-REF            PIC X(14).
           05  PORH-REMARKS               PIC X(120).
           05  PORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORH-CANCELLED-FLAG        PIC X.
           05  PORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORH-TREATY-REF            PIC X(12).
           05  PORH-FILLER          PIC X(18).
