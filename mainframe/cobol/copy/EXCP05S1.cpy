      * ==================================================================
      * COPYBOOK : EXCP05S1 - APAC1PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP05S1.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(16).
           05  EXCP-VESSEL-NAME           PIC X(40).
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-APPROVED-FLAG         PIC X.
           05  EXCP-CURRENCY-CODE         PIC X(3).
           05  EXCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCP-BROKER-REF            PIC X(14).
           05  EXCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCP-FILLER          PIC X(17).
