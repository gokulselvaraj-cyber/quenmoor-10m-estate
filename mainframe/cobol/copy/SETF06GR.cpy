      * ==================================================================
      * COPYBOOK : SETF06GR - AMER1FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF06GR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(10).
           05  SETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETF-QUANTITY              PIC S9(9) COMP.
           05  SETF-CREATED-TS            PIC X(26).
           05  SETF-APPROVED-FLAG         PIC X.
           05  SETF-SETTLEMENT-DATE       PIC 9(8).
           05  SETF-SETTLEMENT-DATE-R REDEFINES SETF-SETTLEMENT-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-BROKER-REF            PIC X(14).
           05  SETF-LINE-COUNT            PIC S9(9) COMP.
           05  SETF-LIEN-FLAG             PIC X.
           05  SETF-CANCELLED-FLAG        PIC X.
           05  SETF-FILLER          PIC X(19).
