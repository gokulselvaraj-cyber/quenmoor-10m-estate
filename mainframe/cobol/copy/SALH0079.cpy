      * ==================================================================
      * COPYBOOK : SALH0079 - HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH0079.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(12).
           05  SALH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALH-LIEN-FLAG             PIC X.
           05  SALH-EFFECTIVE-DATE        PIC 9(8).
           05  SALH-EFFECTIVE-DATE-R REDEFINES SALH-EFFECTIVE-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-CREATED-TS            PIC X(26).
           05  SALH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALH-VOYAGE-REF            PIC X(16).
           05  SALH-SURVEYOR-REF          PIC X(12).
           05  SALH-CREATED-BY            PIC X(12).
           05  SALH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALH-FILLER          PIC X(37).
