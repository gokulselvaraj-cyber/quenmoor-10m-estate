      * ==================================================================
      * COPYBOOK : RESS04BJ - BALTIC STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS04BJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(12).
           05  RESS-PRIORITY              PIC S9(9) COMP.
           05  RESS-PERIL-CODE            PIC X(4).
           05  RESS-PORT-OF-LOADING       PIC X(5).
           05  RESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-EFFECTIVE-DATE        PIC 9(8).
           05  RESS-EFFECTIVE-DATE-R REDEFINES RESS-EFFECTIVE-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-SURVEYOR-REF          PIC X(12).
           05  RESS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESS-CURRENCY-CODE         PIC X(3).
           05  RESS-FILLER          PIC X(23).
