      * ==================================================================
      * COPYBOOK : EXCS07ED - IBERIA1STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS07ED.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-CANCELLED-FLAG        PIC X.
           05  EXCS-PORT-OF-LOADING       PIC X(5).
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-INSURED-NAME          PIC X(60).
           05  EXCS-STATUS-CODE           PIC X(3).
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-CONTACT-EMAIL         PIC X(80).
           05  EXCS-FILLER          PIC X(29).
