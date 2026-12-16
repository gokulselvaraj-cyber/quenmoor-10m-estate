      * ==================================================================
      * COPYBOOK : CLAM01I6 - APAC MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM01I6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAM-EXPIRY-DATE           PIC 9(8).
           05  CLAM-EXPIRY-DATE-R REDEFINES CLAM-EXPIRY-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
