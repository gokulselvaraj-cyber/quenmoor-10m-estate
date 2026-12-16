      * ==================================================================
      * COPYBOOK : DEPR00J9 - REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR00J9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(12).
           05  DEPR-LIEN-FLAG             PIC X.
           05  DEPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPR-SURVEYOR-REF          PIC X(12).
           05  DEPR-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPR-PERIL-CODE            PIC X(4).
           05  DEPR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-VESSEL-NAME           PIC X(40).
           05  DEPR-CREATED-TS            PIC X(26).
           05  DEPR-EFFECTIVE-DATE        PIC 9(8).
           05  DEPR-EFFECTIVE-DATE-R REDEFINES DEPR-EFFECTIVE-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-CANCELLED-FLAG        PIC X.
           05  DEPR-QUANTITY              PIC S9(9) COMP.
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-FILLER          PIC X(37).
