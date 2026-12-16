      * ==================================================================
      * COPYBOOK : INSH0604 - APAC1HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0604.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-SURVEYOR-REF          PIC X(12).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-PORT-OF-LOADING       PIC X(5).
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-FILLER          PIC X(20).
