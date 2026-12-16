      * ==================================================================
      * COPYBOOK : DEPL02NX - NORDIC LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL02NX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(10).
           05  DEPL-PERIL-CODE            PIC X(4).
           05  DEPL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPL-LIEN-FLAG             PIC X.
           05  DEPL-EFFECTIVE-DATE        PIC 9(8).
           05  DEPL-EFFECTIVE-DATE-R REDEFINES DEPL-EFFECTIVE-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-LINE-COUNT            PIC S9(9) COMP.
           05  DEPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPL-UPDATED-TS            PIC X(26).
           05  DEPL-REMARKS               PIC X(120).
           05  DEPL-FILLER          PIC X(37).
