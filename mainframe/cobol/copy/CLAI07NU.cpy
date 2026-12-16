      * ==================================================================
      * COPYBOOK : CLAI07NU - IBERIA1INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI07NU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-BROKER-REF            PIC X(14).
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-LIEN-FLAG             PIC X.
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAI-APPROVED-FLAG         PIC X.
           05  CLAI-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAI-VESSEL-NAME           PIC X(40).
           05  CLAI-SETTLEMENT-DATE       PIC 9(8).
           05  CLAI-SETTLEMENT-DATE-R REDEFINES CLAI-SETTLEMENT-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-PORT-OF-LOADING       PIC X(5).
           05  CLAI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAI-FILLER          PIC X(34).
