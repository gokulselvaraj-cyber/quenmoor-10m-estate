      * ==================================================================
      * COPYBOOK : CARP00ZW - EMEA PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP00ZW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(10).
           05  CARP-PORT-OF-LOADING       PIC X(5).
           05  CARP-CANCELLED-FLAG        PIC X.
           05  CARP-APPROVED-FLAG         PIC X.
           05  CARP-SURVEYOR-REF          PIC X(12).
           05  CARP-SETTLEMENT-DATE       PIC 9(8).
           05  CARP-SETTLEMENT-DATE-R REDEFINES CARP-SETTLEMENT-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARP-UPDATED-TS            PIC X(26).
           05  CARP-FILLER          PIC X(36).
