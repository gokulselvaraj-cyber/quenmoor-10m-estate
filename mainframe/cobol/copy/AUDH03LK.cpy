      * ==================================================================
      * COPYBOOK : AUDH03LK - GULF HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH03LK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(10).
           05  AUDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDH-CREATED-BY            PIC X(12).
           05  AUDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDH-APPROVED-FLAG         PIC X.
           05  AUDH-BROKER-REF            PIC X(14).
           05  AUDH-VOYAGE-REF            PIC X(16).
           05  AUDH-VESSEL-NAME           PIC X(40).
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-FILLER          PIC X(24).
