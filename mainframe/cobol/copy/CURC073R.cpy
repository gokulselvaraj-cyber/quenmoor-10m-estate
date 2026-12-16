      * ==================================================================
      * COPYBOOK : CURC073R - NORDIC1CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC073R.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(10).
           05  CURC-CREATED-TS            PIC X(26).
           05  CURC-TREATY-REF            PIC X(12).
           05  CURC-APPROVED-FLAG         PIC X.
           05  CURC-PORT-OF-LOADING       PIC X(5).
           05  CURC-CURRENCY-CODE         PIC X(3).
           05  CURC-LIEN-FLAG             PIC X.
           05  CURC-CANCELLED-FLAG        PIC X.
           05  CURC-REMARKS               PIC X(120).
           05  CURC-FILLER          PIC X(31).
