      * ==================================================================
      * COPYBOOK : SETF00CR - FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF00CR.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(10).
           05  SETF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETF-VOYAGE-REF            PIC X(16).
           05  SETF-PORT-OF-LOADING       PIC X(5).
           05  SETF-EXPIRY-DATE           PIC 9(8).
           05  SETF-EXPIRY-DATE-R REDEFINES SETF-EXPIRY-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-EFFECTIVE-DATE        PIC 9(8).
           05  SETF-EFFECTIVE-DATE-R REDEFINES SETF-EFFECTIVE-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-UPDATED-TS            PIC X(26).
           05  SETF-LIEN-FLAG             PIC X.
           05  SETF-COUNTRY-CODE          PIC X(2).
           05  SETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETF-BROKER-REF            PIC X(14).
           05  SETF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETF-PERIL-CODE            PIC X(4).
           05  SETF-FILLER          PIC X(19).
