      * ==================================================================
      * COPYBOOK : VOYP07GO - IBERIA1PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP07GO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(16).
           05  VOYP-CREATED-TS            PIC X(26).
           05  VOYP-CURRENCY-CODE         PIC X(3).
           05  VOYP-EXPIRY-DATE           PIC 9(8).
           05  VOYP-EXPIRY-DATE-R REDEFINES VOYP-EXPIRY-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-VESSEL-NAME           PIC X(40).
           05  VOYP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-PERIL-CODE            PIC X(4).
           05  VOYP-REMARKS               PIC X(120).
           05  VOYP-TREATY-REF            PIC X(12).
           05  VOYP-STATUS-CODE           PIC X(3).
           05  VOYP-UPDATED-TS            PIC X(26).
           05  VOYP-CARGO-CLASS           PIC X(4).
           05  VOYP-FILLER          PIC X(16).
