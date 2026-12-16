      * ==================================================================
      * COPYBOOK : INCF0601 - APAC1FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF0601.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(12).
           05  INCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCF-PORT-OF-DISCHARGE     PIC X(5).
           05  INCF-COUNTRY-CODE          PIC X(2).
           05  INCF-EXPIRY-DATE           PIC 9(8).
           05  INCF-EXPIRY-DATE-R REDEFINES INCF-EXPIRY-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-SETTLEMENT-DATE       PIC 9(8).
           05  INCF-SETTLEMENT-DATE-R REDEFINES INCF-SETTLEMENT-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-VESSEL-NAME           PIC X(40).
           05  INCF-BROKER-REF            PIC X(14).
           05  INCF-CONTACT-EMAIL         PIC X(80).
           05  INCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCF-PERIL-CODE            PIC X(4).
           05  INCF-FILLER          PIC X(17).
