      * ==================================================================
      * COPYBOOK : QUOR00U2 - EMEA REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR00U2.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(10).
           05  QUOR-VESSEL-NAME           PIC X(40).
           05  QUOR-INSURED-NAME          PIC X(60).
           05  QUOR-TREATY-REF            PIC X(12).
           05  QUOR-PERIL-CODE            PIC X(4).
           05  QUOR-UPDATED-TS            PIC X(26).
           05  QUOR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOR-LINE-COUNT            PIC S9(9) COMP.
           05  QUOR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOR-LIEN-FLAG             PIC X.
           05  QUOR-EFFECTIVE-DATE        PIC 9(8).
           05  QUOR-EFFECTIVE-DATE-R REDEFINES QUOR-EFFECTIVE-DATE.
               10  QUOR-YYYY  PIC 9(4).
               10  QUOR-MM    PIC 99.
               10  QUOR-DD    PIC 99.
           05  QUOR-PORT-OF-LOADING       PIC X(5).
           05  QUOR-FILLER          PIC X(18).
