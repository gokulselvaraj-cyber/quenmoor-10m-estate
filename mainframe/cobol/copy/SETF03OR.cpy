      * ==================================================================
      * COPYBOOK : SETF03OR - GULF FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF03OR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(16).
           05  SETF-LINE-COUNT            PIC S9(9) COMP.
           05  SETF-PERIL-CODE            PIC X(4).
           05  SETF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETF-STATUS-CODE           PIC X(3).
           05  SETF-PORT-OF-LOADING       PIC X(5).
           05  SETF-EFFECTIVE-DATE        PIC 9(8).
           05  SETF-EFFECTIVE-DATE-R REDEFINES SETF-EFFECTIVE-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-FILLER          PIC X(19).
