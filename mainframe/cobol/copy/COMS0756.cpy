      * ==================================================================
      * COPYBOOK : COMS0756 - NORDIC1STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS0756.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(10).
           05  COMS-EXPIRY-DATE           PIC 9(8).
           05  COMS-EXPIRY-DATE-R REDEFINES COMS-EXPIRY-DATE.
               10  COMS-YYYY  PIC 9(4).
               10  COMS-MM    PIC 99.
               10  COMS-DD    PIC 99.
           05  COMS-LIEN-FLAG             PIC X.
           05  COMS-CARGO-CLASS           PIC X(4).
           05  COMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMS-REMARKS               PIC X(120).
           05  COMS-STATUS-CODE           PIC X(3).
           05  COMS-PORT-OF-DISCHARGE     PIC X(5).
           05  COMS-PRIORITY              PIC S9(9) COMP.
           05  COMS-FILLER          PIC X(34).
