      * ==================================================================
      * COPYBOOK : PERM05CJ - EMEA1MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM05CJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(10).
           05  PERM-COUNTRY-CODE          PIC X(2).
           05  PERM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERM-CANCELLED-FLAG        PIC X.
           05  PERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERM-PERIL-CODE            PIC X(4).
           05  PERM-REMARKS               PIC X(120).
           05  PERM-EFFECTIVE-DATE        PIC 9(8).
           05  PERM-EFFECTIVE-DATE-R REDEFINES PERM-EFFECTIVE-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERM-FILLER          PIC X(35).
