      * ==================================================================
      * COPYBOOK : CONF064Y - AMER1FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF064Y.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONF-SETTLEMENT-DATE       PIC 9(8).
           05  CONF-SETTLEMENT-DATE-R REDEFINES CONF-SETTLEMENT-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-VESSEL-NAME           PIC X(40).
           05  CONF-REMARKS               PIC X(120).
           05  CONF-PRIORITY              PIC S9(9) COMP.
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-LIEN-FLAG             PIC X.
           05  CONF-CONTACT-EMAIL         PIC X(80).
           05  CONF-FILLER          PIC X(26).
