      * ==================================================================
      * COPYBOOK : COMS02P6 - NORDIC STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS02P6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(16).
           05  COMS-CARGO-CLASS           PIC X(4).
           05  COMS-LIEN-FLAG             PIC X.
           05  COMS-SURVEYOR-REF          PIC X(12).
           05  COMS-CREATED-BY            PIC X(12).
           05  COMS-STATUS-CODE           PIC X(3).
           05  COMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMS-FILLER          PIC X(34).
