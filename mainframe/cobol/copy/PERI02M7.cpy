      * ==================================================================
      * COPYBOOK : PERI02M7 - NORDIC INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI02M7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(10).
           05  PERI-LIEN-FLAG             PIC X.
           05  PERI-TREATY-REF            PIC X(12).
           05  PERI-LINE-COUNT            PIC S9(9) COMP.
           05  PERI-CREATED-TS            PIC X(26).
           05  PERI-EXPIRY-DATE           PIC 9(8).
           05  PERI-EXPIRY-DATE-R REDEFINES PERI-EXPIRY-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERI-STATUS-CODE           PIC X(3).
           05  PERI-PERIL-CODE            PIC X(4).
           05  PERI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERI-INSURED-NAME          PIC X(60).
           05  PERI-PORT-OF-LOADING       PIC X(5).
           05  PERI-FILLER          PIC X(23).
