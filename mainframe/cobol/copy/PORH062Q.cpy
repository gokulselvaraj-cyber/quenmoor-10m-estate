      * ==================================================================
      * COPYBOOK : PORH062Q - APAC1HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH062Q.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(16).
           05  PORH-PERIL-CODE            PIC X(4).
           05  PORH-COUNTRY-CODE          PIC X(2).
           05  PORH-EXPIRY-DATE           PIC 9(8).
           05  PORH-EXPIRY-DATE-R REDEFINES PORH-EXPIRY-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-LINE-COUNT            PIC S9(9) COMP.
           05  PORH-VESSEL-NAME           PIC X(40).
           05  PORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORH-PORT-OF-DISCHARGE     PIC X(5).
           05  PORH-VOYAGE-REF            PIC X(16).
           05  PORH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORH-LIEN-FLAG             PIC X.
           05  PORH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORH-FILLER          PIC X(18).
