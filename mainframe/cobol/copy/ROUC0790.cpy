      * ==================================================================
      * COPYBOOK : ROUC0790 - IBERIA1CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC0790.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(10).
           05  ROUC-LIEN-FLAG             PIC X.
           05  ROUC-INSURED-NAME          PIC X(60).
           05  ROUC-PERIL-CODE            PIC X(4).
           05  ROUC-CREATED-TS            PIC X(26).
           05  ROUC-VOYAGE-REF            PIC X(16).
           05  ROUC-CONTACT-EMAIL         PIC X(80).
           05  ROUC-EXPIRY-DATE           PIC 9(8).
           05  ROUC-EXPIRY-DATE-R REDEFINES ROUC-EXPIRY-DATE.
               10  ROUC-YYYY  PIC 9(4).
               10  ROUC-MM    PIC 99.
               10  ROUC-DD    PIC 99.
           05  ROUC-FILLER          PIC X(28).
