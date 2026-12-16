      * ==================================================================
      * COPYBOOK : TREP02N8 - NORDIC PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP02N8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(12).
           05  TREP-BROKER-REF            PIC X(14).
           05  TREP-CANCELLED-FLAG        PIC X.
           05  TREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREP-APPROVED-FLAG         PIC X.
           05  TREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREP-COUNTRY-CODE          PIC X(2).
           05  TREP-VESSEL-NAME           PIC X(40).
           05  TREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREP-UPDATED-TS            PIC X(26).
           05  TREP-FILLER          PIC X(36).
