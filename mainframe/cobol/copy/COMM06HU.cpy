      * ==================================================================
      * COPYBOOK : COMM06HU - AMER1MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM06HU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(12).
           05  COMM-PORT-OF-LOADING       PIC X(5).
           05  COMM-EXPIRY-DATE           PIC 9(8).
           05  COMM-EXPIRY-DATE-R REDEFINES COMM-EXPIRY-DATE.
               10  COMM-YYYY  PIC 9(4).
               10  COMM-MM    PIC 99.
               10  COMM-DD    PIC 99.
           05  COMM-PERIL-CODE            PIC X(4).
           05  COMM-REMARKS               PIC X(120).
           05  COMM-CANCELLED-FLAG        PIC X.
           05  COMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMM-TREATY-REF            PIC X(12).
           05  COMM-FILLER          PIC X(34).
