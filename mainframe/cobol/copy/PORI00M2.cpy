      * ==================================================================
      * COPYBOOK : PORI00M2 - EMEA INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI00M2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(16).
           05  PORI-STATUS-CODE           PIC X(3).
           05  PORI-CURRENCY-CODE         PIC X(3).
           05  PORI-EFFECTIVE-DATE        PIC 9(8).
           05  PORI-EFFECTIVE-DATE-R REDEFINES PORI-EFFECTIVE-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-EXPIRY-DATE           PIC 9(8).
           05  PORI-EXPIRY-DATE-R REDEFINES PORI-EXPIRY-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-APPROVED-FLAG         PIC X.
           05  PORI-QUANTITY              PIC S9(9) COMP.
           05  PORI-VOYAGE-REF            PIC X(16).
           05  PORI-FILLER          PIC X(18).
