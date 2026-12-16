      * ==================================================================
      * COPYBOOK : EXCP0581 - EMEA1PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP0581.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(10).
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCP-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-BROKER-REF            PIC X(14).
           05  EXCP-STATUS-CODE           PIC X(3).
           05  EXCP-FILLER          PIC X(17).
