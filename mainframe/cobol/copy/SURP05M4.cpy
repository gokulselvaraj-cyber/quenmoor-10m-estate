      * ==================================================================
      * COPYBOOK : SURP05M4 - APAC1PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP05M4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(16).
           05  SURP-VESSEL-NAME           PIC X(40).
           05  SURP-CARGO-CLASS           PIC X(4).
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURP-PORT-OF-LOADING       PIC X(5).
           05  SURP-LINE-COUNT            PIC S9(9) COMP.
           05  SURP-SURVEYOR-REF          PIC X(12).
           05  SURP-UPDATED-TS            PIC X(26).
           05  SURP-CREATED-TS            PIC X(26).
           05  SURP-VOYAGE-REF            PIC X(16).
           05  SURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURP-INSURED-NAME          PIC X(60).
           05  SURP-FILLER          PIC X(20).
