      * ==================================================================
      * COPYBOOK : WARI01VZ - AMER INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI01VZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(12).
           05  WARI-EFFECTIVE-DATE        PIC 9(8).
           05  WARI-EFFECTIVE-DATE-R REDEFINES WARI-EFFECTIVE-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-CREATED-BY            PIC X(12).
           05  WARI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARI-SURVEYOR-REF          PIC X(12).
           05  WARI-COUNTRY-CODE          PIC X(2).
           05  WARI-CANCELLED-FLAG        PIC X.
           05  WARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARI-VOYAGE-REF            PIC X(16).
           05  WARI-FILLER          PIC X(39).
