      * ==================================================================
      * COPYBOOK : DEPT075L - NORDIC1TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT075L.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(12).
           05  DEPT-STATUS-CODE           PIC X(3).
           05  DEPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-CURRENCY-CODE         PIC X(3).
           05  DEPT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPT-CANCELLED-FLAG        PIC X.
           05  DEPT-EFFECTIVE-DATE        PIC 9(8).
           05  DEPT-EFFECTIVE-DATE-R REDEFINES DEPT-EFFECTIVE-DATE.
               10  DEPT-YYYY  PIC 9(4).
               10  DEPT-MM    PIC 99.
               10  DEPT-DD    PIC 99.
           05  DEPT-CARGO-CLASS           PIC X(4).
           05  DEPT-VOYAGE-REF            PIC X(16).
           05  DEPT-FILLER          PIC X(25).
