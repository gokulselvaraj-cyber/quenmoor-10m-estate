      * ==================================================================
      * COPYBOOK : SURP01Q4 - AMER PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP01Q4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(16).
           05  SURP-CREATED-BY            PIC X(12).
           05  SURP-CANCELLED-FLAG        PIC X.
           05  SURP-CONTACT-EMAIL         PIC X(80).
           05  SURP-PERIL-CODE            PIC X(4).
           05  SURP-VOYAGE-REF            PIC X(16).
           05  SURP-REMARKS               PIC X(120).
           05  SURP-PORT-OF-LOADING       PIC X(5).
           05  SURP-CREATED-TS            PIC X(26).
           05  SURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURP-FILLER          PIC X(20).
