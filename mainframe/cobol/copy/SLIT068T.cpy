      * ==================================================================
      * COPYBOOK : SLIT068T - AMER1TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT068T.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-CREATED-TS            PIC X(26).
           05  SLIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIT-CANCELLED-FLAG        PIC X.
           05  SLIT-STATUS-CODE           PIC X(3).
           05  SLIT-VESSEL-NAME           PIC X(40).
           05  SLIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-APPROVED-FLAG         PIC X.
           05  SLIT-EFFECTIVE-DATE        PIC 9(8).
           05  SLIT-EFFECTIVE-DATE-R REDEFINES SLIT-EFFECTIVE-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-QUANTITY              PIC S9(9) COMP.
           05  SLIT-REMARKS               PIC X(120).
           05  SLIT-FILLER          PIC X(21).
