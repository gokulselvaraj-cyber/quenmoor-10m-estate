      * ==================================================================
      * COPYBOOK : CONF04E0 - BALTIC FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF04E0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-EXPIRY-DATE           PIC 9(8).
           05  CONF-EXPIRY-DATE-R REDEFINES CONF-EXPIRY-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-CARGO-CLASS           PIC X(4).
           05  CONF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONF-LIEN-FLAG             PIC X.
           05  CONF-CONTACT-EMAIL         PIC X(80).
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-PRIORITY              PIC S9(9) COMP.
           05  CONF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONF-CREATED-TS            PIC X(26).
           05  CONF-FILLER          PIC X(16).
