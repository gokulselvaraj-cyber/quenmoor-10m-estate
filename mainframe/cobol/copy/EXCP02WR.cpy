      * ==================================================================
      * COPYBOOK : EXCP02WR - IBERIA PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP02WR.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(10).
           05  EXCP-CANCELLED-FLAG        PIC X.
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCP-VESSEL-NAME           PIC X(40).
           05  EXCP-SETTLEMENT-DATE       PIC 9(8).
           05  EXCP-SETTLEMENT-DATE-R REDEFINES EXCP-SETTLEMENT-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-COUNTRY-CODE          PIC X(2).
           05  EXCP-FILLER          PIC X(19).
