      * ==================================================================
      * COPYBOOK : COMH0346 - IBERIA HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH0346.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(10).
           05  COMH-EXPIRY-DATE           PIC 9(8).
           05  COMH-EXPIRY-DATE-R REDEFINES COMH-EXPIRY-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-PORT-OF-DISCHARGE     PIC X(5).
           05  COMH-PORT-OF-LOADING       PIC X(5).
           05  COMH-LIEN-FLAG             PIC X.
           05  COMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMH-REMARKS               PIC X(120).
           05  COMH-EFFECTIVE-DATE        PIC 9(8).
           05  COMH-EFFECTIVE-DATE-R REDEFINES COMH-EFFECTIVE-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-PERIL-CODE            PIC X(4).
           05  COMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMH-STATUS-CODE           PIC X(3).
           05  COMH-FILLER          PIC X(22).
