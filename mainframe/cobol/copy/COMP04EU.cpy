      * ==================================================================
      * COPYBOOK : COMP04EU - BALTIC PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP04EU.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(16).
           05  COMP-LIEN-FLAG             PIC X.
           05  COMP-EFFECTIVE-DATE        PIC 9(8).
           05  COMP-EFFECTIVE-DATE-R REDEFINES COMP-EFFECTIVE-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMP-CARGO-CLASS           PIC X(4).
           05  COMP-CANCELLED-FLAG        PIC X.
           05  COMP-STATUS-CODE           PIC X(3).
           05  COMP-REMARKS               PIC X(120).
           05  COMP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMP-FILLER          PIC X(22).
