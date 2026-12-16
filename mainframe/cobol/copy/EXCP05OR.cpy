      * ==================================================================
      * COPYBOOK : EXCP05OR - APAC1PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP05OR.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-CURRENCY-CODE         PIC X(3).
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCP-LIEN-FLAG             PIC X.
           05  EXCP-PRIORITY              PIC S9(9) COMP.
           05  EXCP-FILLER          PIC X(19).
