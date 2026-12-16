      * ==================================================================
      * COPYBOOK : CLAM06PP - NORDIC1MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM06PP.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-PORT-OF-LOADING       PIC X(5).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-EFFECTIVE-DATE        PIC 9(8).
           05  CLAM-EFFECTIVE-DATE-R REDEFINES CLAM-EFFECTIVE-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-FILLER          PIC X(29).
