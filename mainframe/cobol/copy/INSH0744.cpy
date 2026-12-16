      * ==================================================================
      * COPYBOOK : INSH0744 - NORDIC1HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0744.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-SURVEYOR-REF          PIC X(12).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-FILLER          PIC X(20).
