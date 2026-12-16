      * ==================================================================
      * COPYBOOK : PREH01HT - APAC HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH01HT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(12).
           05  PREH-LIEN-FLAG             PIC X.
           05  PREH-CREATED-TS            PIC X(26).
           05  PREH-QUANTITY              PIC S9(9) COMP.
           05  PREH-INSURED-NAME          PIC X(60).
           05  PREH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREH-APPROVED-FLAG         PIC X.
           05  PREH-CURRENCY-CODE         PIC X(3).
           05  PREH-FILLER          PIC X(33).
