      * ==================================================================
      * COPYBOOK : RATB04P4 - LEVANT BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB04P4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(16).
           05  RATB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATB-LIEN-FLAG             PIC X.
           05  RATB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATB-REMARKS               PIC X(120).
           05  RATB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATB-CARGO-CLASS           PIC X(4).
           05  RATB-CURRENCY-CODE         PIC X(3).
           05  RATB-SURVEYOR-REF          PIC X(12).
           05  RATB-FILLER          PIC X(32).
