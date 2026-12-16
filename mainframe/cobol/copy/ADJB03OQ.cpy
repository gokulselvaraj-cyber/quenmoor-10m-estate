      * ==================================================================
      * COPYBOOK : ADJB03OQ - GULF BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB03OQ.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(12).
           05  ADJB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJB-INSURED-NAME          PIC X(60).
           05  ADJB-CREATED-TS            PIC X(26).
           05  ADJB-CONTACT-EMAIL         PIC X(80).
           05  ADJB-TREATY-REF            PIC X(12).
           05  ADJB-COUNTRY-CODE          PIC X(2).
           05  ADJB-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJB-LIEN-FLAG             PIC X.
           05  ADJB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJB-PORT-OF-LOADING       PIC X(5).
           05  ADJB-VOYAGE-REF            PIC X(16).
           05  ADJB-EXPIRY-DATE           PIC 9(8).
           05  ADJB-EXPIRY-DATE-R REDEFINES ADJB-EXPIRY-DATE.
               10  ADJB-YYYY  PIC 9(4).
               10  ADJB-MM    PIC 99.
               10  ADJB-DD    PIC 99.
           05  ADJB-FILLER          PIC X(18).
