      * ==================================================================
      * COPYBOOK : SALF06Q9 - NORDIC1FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF06Q9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-SETTLEMENT-DATE       PIC 9(8).
           05  SALF-SETTLEMENT-DATE-R REDEFINES SALF-SETTLEMENT-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-CREATED-BY            PIC X(12).
           05  SALF-PORT-OF-LOADING       PIC X(5).
           05  SALF-LIEN-FLAG             PIC X.
           05  SALF-TREATY-REF            PIC X(12).
           05  SALF-COUNTRY-CODE          PIC X(2).
           05  SALF-CARGO-CLASS           PIC X(4).
           05  SALF-STATUS-CODE           PIC X(3).
           05  SALF-CANCELLED-FLAG        PIC X.
           05  SALF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALF-INSURED-NAME          PIC X(60).
           05  SALF-FILLER          PIC X(25).
