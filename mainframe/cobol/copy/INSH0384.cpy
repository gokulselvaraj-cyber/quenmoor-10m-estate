      * ==================================================================
      * COPYBOOK : INSH0384 - IBERIA HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0384.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-VESSEL-NAME           PIC X(40).
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-CREATED-TS            PIC X(26).
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-FILLER          PIC X(20).
