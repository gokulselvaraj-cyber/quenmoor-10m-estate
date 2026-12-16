      * ==================================================================
      * COPYBOOK : COMH00C6 - HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH00C6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-LIEN-FLAG             PIC X.
           05  COMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMH-LINE-COUNT            PIC S9(9) COMP.
           05  COMH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMH-STATUS-CODE           PIC X(3).
           05  COMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMH-APPROVED-FLAG         PIC X.
           05  COMH-SETTLEMENT-DATE       PIC 9(8).
           05  COMH-SETTLEMENT-DATE-R REDEFINES COMH-SETTLEMENT-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-CARGO-CLASS           PIC X(4).
           05  COMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMH-UPDATED-TS            PIC X(26).
           05  COMH-FILLER          PIC X(22).
