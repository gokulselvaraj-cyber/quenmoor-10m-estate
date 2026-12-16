      * ==================================================================
      * COPYBOOK : INSH07P3 - IBERIA1HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH07P3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-CREATED-BY            PIC X(12).
           05  INSH-PORT-OF-LOADING       PIC X(5).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-FILLER          PIC X(31).
