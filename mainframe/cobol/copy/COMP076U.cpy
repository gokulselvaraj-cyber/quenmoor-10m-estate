      * ==================================================================
      * COPYBOOK : COMP076U - NORDIC1PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP076U.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(10).
           05  COMP-CARGO-CLASS           PIC X(4).
           05  COMP-CREATED-TS            PIC X(26).
           05  COMP-TREATY-REF            PIC X(12).
           05  COMP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMP-CANCELLED-FLAG        PIC X.
           05  COMP-REMARKS               PIC X(120).
           05  COMP-CONTACT-EMAIL         PIC X(80).
           05  COMP-PORT-OF-LOADING       PIC X(5).
           05  COMP-EXPIRY-DATE           PIC 9(8).
           05  COMP-EXPIRY-DATE-R REDEFINES COMP-EXPIRY-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-VOYAGE-REF            PIC X(16).
           05  COMP-PERIL-CODE            PIC X(4).
           05  COMP-FILLER          PIC X(22).
