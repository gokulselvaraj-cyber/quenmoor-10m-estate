      * ==================================================================
      * COPYBOOK : EXPP04UL - LEVANT PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP04UL.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(16).
           05  EXPP-LINE-COUNT            PIC S9(9) COMP.
           05  EXPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPP-VOYAGE-REF            PIC X(16).
           05  EXPP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPP-CURRENCY-CODE         PIC X(3).
           05  EXPP-BROKER-REF            PIC X(14).
           05  EXPP-CREATED-TS            PIC X(26).
           05  EXPP-TREATY-REF            PIC X(12).
           05  EXPP-REMARKS               PIC X(120).
           05  EXPP-CANCELLED-FLAG        PIC X.
           05  EXPP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPP-FILLER          PIC X(37).
