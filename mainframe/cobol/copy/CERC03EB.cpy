      * ==================================================================
      * COPYBOOK : CERC03EB - GULF CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC03EB.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(10).
           05  CERC-APPROVED-FLAG         PIC X.
           05  CERC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-CREATED-BY            PIC X(12).
           05  CERC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-INSURED-NAME          PIC X(60).
           05  CERC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERC-PORT-OF-LOADING       PIC X(5).
           05  CERC-EXPIRY-DATE           PIC 9(8).
           05  CERC-EXPIRY-DATE-R REDEFINES CERC-EXPIRY-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-FILLER          PIC X(27).
