      * ==================================================================
      * COPYBOOK : EXPL01K9 - APAC LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL01K9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPL-VESSEL-NAME           PIC X(40).
           05  EXPL-CANCELLED-FLAG        PIC X.
           05  EXPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPL-CONTACT-EMAIL         PIC X(80).
           05  EXPL-CREATED-TS            PIC X(26).
           05  EXPL-STATUS-CODE           PIC X(3).
           05  EXPL-QUANTITY              PIC S9(9) COMP.
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-FILLER          PIC X(25).
