      * ==================================================================
      * COPYBOOK : ALLH01UM - AMER HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH01UM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(16).
           05  ALLH-VOYAGE-REF            PIC X(16).
           05  ALLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-SURVEYOR-REF          PIC X(12).
           05  ALLH-BROKER-REF            PIC X(14).
           05  ALLH-PORT-OF-LOADING       PIC X(5).
           05  ALLH-CREATED-TS            PIC X(26).
           05  ALLH-EFFECTIVE-DATE        PIC 9(8).
           05  ALLH-EFFECTIVE-DATE-R REDEFINES ALLH-EFFECTIVE-DATE.
               10  ALLH-YYYY  PIC 9(4).
               10  ALLH-MM    PIC 99.
               10  ALLH-DD    PIC 99.
           05  ALLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLH-PRIORITY              PIC S9(9) COMP.
           05  ALLH-UPDATED-TS            PIC X(26).
           05  ALLH-TREATY-REF            PIC X(12).
           05  ALLH-QUANTITY              PIC S9(9) COMP.
           05  ALLH-FILLER          PIC X(38).
