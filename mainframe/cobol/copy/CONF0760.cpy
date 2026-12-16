      * ==================================================================
      * COPYBOOK : CONF0760 - NORDIC1FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF0760.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-EFFECTIVE-DATE        PIC 9(8).
           05  CONF-EFFECTIVE-DATE-R REDEFINES CONF-EFFECTIVE-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-EXPIRY-DATE           PIC 9(8).
           05  CONF-EXPIRY-DATE-R REDEFINES CONF-EXPIRY-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-SURVEYOR-REF          PIC X(12).
           05  CONF-INSURED-NAME          PIC X(60).
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-LIEN-FLAG             PIC X.
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-FILLER          PIC X(16).
