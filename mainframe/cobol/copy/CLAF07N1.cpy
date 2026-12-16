      * ==================================================================
      * COPYBOOK : CLAF07N1 - IBERIA1FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF07N1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(16).
           05  CLAF-COUNTRY-CODE          PIC X(2).
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-BROKER-REF            PIC X(14).
           05  CLAF-PRIORITY              PIC S9(9) COMP.
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-EFFECTIVE-DATE        PIC 9(8).
           05  CLAF-EFFECTIVE-DATE-R REDEFINES CLAF-EFFECTIVE-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-PERIL-CODE            PIC X(4).
           05  CLAF-UPDATED-TS            PIC X(26).
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-LINE-COUNT            PIC S9(9) COMP.
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-LIEN-FLAG             PIC X.
           05  CLAF-FILLER          PIC X(29).
