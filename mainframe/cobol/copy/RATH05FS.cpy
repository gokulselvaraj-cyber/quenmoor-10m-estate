      * ==================================================================
      * COPYBOOK : RATH05FS - EMEA1HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH05FS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(10).
           05  RATH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATH-LIEN-FLAG             PIC X.
           05  RATH-CANCELLED-FLAG        PIC X.
           05  RATH-TREATY-REF            PIC X(12).
           05  RATH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATH-VOYAGE-REF            PIC X(16).
           05  RATH-LINE-COUNT            PIC S9(9) COMP.
           05  RATH-PORT-OF-LOADING       PIC X(5).
           05  RATH-VESSEL-NAME           PIC X(40).
           05  RATH-CURRENCY-CODE         PIC X(3).
           05  RATH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATH-COUNTRY-CODE          PIC X(2).
           05  RATH-FILLER          PIC X(32).
