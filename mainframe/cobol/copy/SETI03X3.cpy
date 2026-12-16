      * ==================================================================
      * COPYBOOK : SETI03X3 - BALTIC INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI03X3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETI-STATUS-CODE           PIC X(3).
           05  SETI-PRIORITY              PIC S9(9) COMP.
           05  SETI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETI-SETTLEMENT-DATE       PIC 9(8).
           05  SETI-SETTLEMENT-DATE-R REDEFINES SETI-SETTLEMENT-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-PORT-OF-DISCHARGE     PIC X(5).
           05  SETI-APPROVED-FLAG         PIC X.
           05  SETI-CURRENCY-CODE         PIC X(3).
           05  SETI-FILLER          PIC X(31).
