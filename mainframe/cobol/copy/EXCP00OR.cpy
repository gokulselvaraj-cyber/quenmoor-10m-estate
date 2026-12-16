      * ==================================================================
      * COPYBOOK : EXCP00OR - EMEA PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP00OR.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-VESSEL-NAME           PIC X(40).
           05  EXCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCP-LIEN-FLAG             PIC X.
           05  EXCP-CANCELLED-FLAG        PIC X.
           05  EXCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCP-APPROVED-FLAG         PIC X.
           05  EXCP-FILLER          PIC X(19).
