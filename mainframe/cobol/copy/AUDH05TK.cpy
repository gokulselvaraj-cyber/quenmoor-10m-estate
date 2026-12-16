      * ==================================================================
      * COPYBOOK : AUDH05TK - APAC1HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH05TK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(10).
           05  AUDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDH-QUANTITY              PIC S9(9) COMP.
           05  AUDH-VESSEL-NAME           PIC X(40).
           05  AUDH-EXPIRY-DATE           PIC 9(8).
           05  AUDH-EXPIRY-DATE-R REDEFINES AUDH-EXPIRY-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-LIEN-FLAG             PIC X.
           05  AUDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDH-TREATY-REF            PIC X(12).
           05  AUDH-COUNTRY-CODE          PIC X(2).
           05  AUDH-SETTLEMENT-DATE       PIC 9(8).
           05  AUDH-SETTLEMENT-DATE-R REDEFINES AUDH-SETTLEMENT-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDH-FILLER          PIC X(24).
