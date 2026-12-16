      * ==================================================================
      * COPYBOOK : QUOF03PE - GULF FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF03PE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(16).
           05  QUOF-PERIL-CODE            PIC X(4).
           05  QUOF-INSURED-NAME          PIC X(60).
           05  QUOF-COUNTRY-CODE          PIC X(2).
           05  QUOF-EFFECTIVE-DATE        PIC 9(8).
           05  QUOF-EFFECTIVE-DATE-R REDEFINES QUOF-EFFECTIVE-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-PRIORITY              PIC S9(9) COMP.
           05  QUOF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOF-UPDATED-TS            PIC X(26).
           05  QUOF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOF-FILLER          PIC X(18).
