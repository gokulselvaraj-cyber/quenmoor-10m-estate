      * ==================================================================
      * COPYBOOK : CESR01R7 - AMER REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR01R7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(10).
           05  CESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESR-SURVEYOR-REF          PIC X(12).
           05  CESR-VOYAGE-REF            PIC X(16).
           05  CESR-APPROVED-FLAG         PIC X.
           05  CESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESR-CANCELLED-FLAG        PIC X.
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-TREATY-REF            PIC X(12).
           05  CESR-EFFECTIVE-DATE        PIC 9(8).
           05  CESR-EFFECTIVE-DATE-R REDEFINES CESR-EFFECTIVE-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-CURRENCY-CODE         PIC X(3).
           05  CESR-FILLER          PIC X(35).
