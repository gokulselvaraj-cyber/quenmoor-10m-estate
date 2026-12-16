      * ==================================================================
      * COPYBOOK : SURS07SG - GULF1STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS07SG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(12).
           05  SURS-CANCELLED-FLAG        PIC X.
           05  SURS-LINE-COUNT            PIC S9(9) COMP.
           05  SURS-APPROVED-FLAG         PIC X.
           05  SURS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURS-STATUS-CODE           PIC X(3).
           05  SURS-CREATED-BY            PIC X(12).
           05  SURS-FILLER          PIC X(32).
