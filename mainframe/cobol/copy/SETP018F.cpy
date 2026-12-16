      * ==================================================================
      * COPYBOOK : SETP018F - APAC PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP018F.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(10).
           05  SETP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETP-PORT-OF-DISCHARGE     PIC X(5).
           05  SETP-LIEN-FLAG             PIC X.
           05  SETP-PERIL-CODE            PIC X(4).
           05  SETP-REMARKS               PIC X(120).
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-EFFECTIVE-DATE        PIC 9(8).
           05  SETP-EFFECTIVE-DATE-R REDEFINES SETP-EFFECTIVE-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-FILLER          PIC X(31).
