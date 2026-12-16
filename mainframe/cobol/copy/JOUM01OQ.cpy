      * ==================================================================
      * COPYBOOK : JOUM01OQ - AMER MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM01OQ.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(16).
           05  JOUM-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUM-CREATED-TS            PIC X(26).
           05  JOUM-LIEN-FLAG             PIC X.
           05  JOUM-COUNTRY-CODE          PIC X(2).
           05  JOUM-CARGO-CLASS           PIC X(4).
           05  JOUM-LINE-COUNT            PIC S9(9) COMP.
           05  JOUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUM-PORT-OF-LOADING       PIC X(5).
           05  JOUM-CURRENCY-CODE         PIC X(3).
           05  JOUM-QUANTITY              PIC S9(9) COMP.
           05  JOUM-UPDATED-TS            PIC X(26).
           05  JOUM-FILLER          PIC X(18).
