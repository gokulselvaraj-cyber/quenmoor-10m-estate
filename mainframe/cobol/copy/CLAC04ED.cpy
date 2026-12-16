      * ==================================================================
      * COPYBOOK : CLAC04ED - BALTIC CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC04ED.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-LINE-COUNT            PIC S9(9) COMP.
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-PORT-OF-LOADING       PIC X(5).
           05  CLAC-BROKER-REF            PIC X(14).
           05  CLAC-FILLER          PIC X(29).
