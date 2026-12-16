      * ==================================================================
      * COPYBOOK : PORI0522 - EMEA1INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI0522.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(16).
           05  PORI-STATUS-CODE           PIC X(3).
           05  PORI-PORT-OF-DISCHARGE     PIC X(5).
           05  PORI-TREATY-REF            PIC X(12).
           05  PORI-APPROVED-FLAG         PIC X.
           05  PORI-EFFECTIVE-DATE        PIC 9(8).
           05  PORI-EFFECTIVE-DATE-R REDEFINES PORI-EFFECTIVE-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-CURRENCY-CODE         PIC X(3).
           05  PORI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORI-SURVEYOR-REF          PIC X(12).
           05  PORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORI-CREATED-TS            PIC X(26).
           05  PORI-FILLER          PIC X(18).
