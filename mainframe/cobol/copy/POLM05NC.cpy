      * ==================================================================
      * COPYBOOK : POLM05NC - APAC1MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM05NC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(16).
           05  POLM-CONTACT-EMAIL         PIC X(80).
           05  POLM-UPDATED-TS            PIC X(26).
           05  POLM-CANCELLED-FLAG        PIC X.
           05  POLM-CREATED-TS            PIC X(26).
           05  POLM-CREATED-BY            PIC X(12).
           05  POLM-PORT-OF-DISCHARGE     PIC X(5).
           05  POLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLM-LINE-COUNT            PIC S9(9) COMP.
           05  POLM-VOYAGE-REF            PIC X(16).
           05  POLM-APPROVED-FLAG         PIC X.
           05  POLM-CARGO-CLASS           PIC X(4).
           05  POLM-FILLER          PIC X(16).
