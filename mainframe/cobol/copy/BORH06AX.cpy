      * ==================================================================
      * COPYBOOK : BORH06AX - AMER1HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH06AX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(12).
           05  BORH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORH-CREATED-TS            PIC X(26).
           05  BORH-EFFECTIVE-DATE        PIC 9(8).
           05  BORH-EFFECTIVE-DATE-R REDEFINES BORH-EFFECTIVE-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORH-CARGO-CLASS           PIC X(4).
           05  BORH-SURVEYOR-REF          PIC X(12).
           05  BORH-QUANTITY              PIC S9(9) COMP.
           05  BORH-PRIORITY              PIC S9(9) COMP.
           05  BORH-FILLER          PIC X(25).
