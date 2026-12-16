      * ==================================================================
      * COPYBOOK : CLAI06JU - AMER1INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI06JU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(12).
           05  CLAI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAI-STATUS-CODE           PIC X(3).
           05  CLAI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAI-EFFECTIVE-DATE        PIC 9(8).
           05  CLAI-EFFECTIVE-DATE-R REDEFINES CLAI-EFFECTIVE-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-APPROVED-FLAG         PIC X.
           05  CLAI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAI-FILLER          PIC X(34).
