      * ==================================================================
      * COPYBOOK : BORH02EX - NORDIC HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH02EX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(10).
           05  BORH-QUANTITY              PIC S9(9) COMP.
           05  BORH-COUNTRY-CODE          PIC X(2).
           05  BORH-PORT-OF-LOADING       PIC X(5).
           05  BORH-LINE-COUNT            PIC S9(9) COMP.
           05  BORH-BROKER-REF            PIC X(14).
           05  BORH-APPROVED-FLAG         PIC X.
           05  BORH-REMARKS               PIC X(120).
           05  BORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-INSURED-NAME          PIC X(60).
           05  BORH-CREATED-BY            PIC X(12).
           05  BORH-TREATY-REF            PIC X(12).
           05  BORH-FILLER          PIC X(25).
