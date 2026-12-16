      * ==================================================================
      * COPYBOOK : INSH02DM - NORDIC HULL INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH02DM.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSPECTION-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-SETTLEMENT-DATE       PIC 9(8).
           05  INSH-SETTLEMENT-DATE-R REDEFINES INSH-SETTLEMENT-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSH-FILLER          PIC X(26).
