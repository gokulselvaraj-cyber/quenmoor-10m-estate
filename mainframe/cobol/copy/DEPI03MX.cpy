      * ==================================================================
      * COPYBOOK : DEPI03MX - GULF INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI03MX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-CREATED-BY            PIC X(12).
           05  DEPI-EXPIRY-DATE           PIC 9(8).
           05  DEPI-EXPIRY-DATE-R REDEFINES DEPI-EXPIRY-DATE.
               10  DEPI-YYYY  PIC 9(4).
               10  DEPI-MM    PIC 99.
               10  DEPI-DD    PIC 99.
           05  DEPI-UPDATED-TS            PIC X(26).
           05  DEPI-CREATED-TS            PIC X(26).
           05  DEPI-CANCELLED-FLAG        PIC X.
           05  DEPI-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPI-FILLER          PIC X(25).
