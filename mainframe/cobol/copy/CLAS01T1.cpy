      * ==================================================================
      * COPYBOOK : CLAS01T1 - AMER STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS01T1.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAS-EFFECTIVE-DATE        PIC 9(8).
           05  CLAS-EFFECTIVE-DATE-R REDEFINES CLAS-EFFECTIVE-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-SURVEYOR-REF          PIC X(12).
           05  CLAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAS-CANCELLED-FLAG        PIC X.
           05  CLAS-FILLER          PIC X(29).
