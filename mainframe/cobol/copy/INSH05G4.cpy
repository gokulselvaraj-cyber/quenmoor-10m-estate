      * ==================================================================
      * COPYBOOK : INSH05G4 - EMEA1HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH05G4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-LIEN-FLAG             PIC X.
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-FILLER          PIC X(20).
