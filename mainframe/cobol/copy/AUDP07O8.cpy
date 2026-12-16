      * ==================================================================
      * COPYBOOK : AUDP07O8 - IBERIA1PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP07O8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(10).
           05  AUDP-STATUS-CODE           PIC X(3).
           05  AUDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDP-EFFECTIVE-DATE        PIC 9(8).
           05  AUDP-EFFECTIVE-DATE-R REDEFINES AUDP-EFFECTIVE-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-EXPIRY-DATE           PIC 9(8).
           05  AUDP-EXPIRY-DATE-R REDEFINES AUDP-EXPIRY-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDP-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDP-BROKER-REF            PIC X(14).
           05  AUDP-PORT-OF-LOADING       PIC X(5).
           05  AUDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDP-CREATED-TS            PIC X(26).
           05  AUDP-PERIL-CODE            PIC X(4).
           05  AUDP-FILLER          PIC X(24).
