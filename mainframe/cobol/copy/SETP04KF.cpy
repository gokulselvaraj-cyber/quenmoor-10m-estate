      * ==================================================================
      * COPYBOOK : SETP04KF - LEVANT PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP04KF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(10).
           05  SETP-CARGO-CLASS           PIC X(4).
           05  SETP-VOYAGE-REF            PIC X(16).
           05  SETP-APPROVED-FLAG         PIC X.
           05  SETP-CANCELLED-FLAG        PIC X.
           05  SETP-PORT-OF-LOADING       PIC X(5).
           05  SETP-INSURED-NAME          PIC X(60).
           05  SETP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-LINE-COUNT            PIC S9(9) COMP.
           05  SETP-FILLER          PIC X(31).
