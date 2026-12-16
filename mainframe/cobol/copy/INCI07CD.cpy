      * ==================================================================
      * COPYBOOK : INCI07CD - IBERIA1INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI07CD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(10).
           05  INCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCI-EXPIRY-DATE           PIC 9(8).
           05  INCI-EXPIRY-DATE-R REDEFINES INCI-EXPIRY-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-EFFECTIVE-DATE        PIC 9(8).
           05  INCI-EFFECTIVE-DATE-R REDEFINES INCI-EFFECTIVE-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCI-VOYAGE-REF            PIC X(16).
           05  INCI-PRIORITY              PIC S9(9) COMP.
           05  INCI-LIEN-FLAG             PIC X.
           05  INCI-CREATED-TS            PIC X(26).
           05  INCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCI-PORT-OF-LOADING       PIC X(5).
           05  INCI-FILLER          PIC X(29).
