      * ==================================================================
      * COPYBOOK : INSH02P3 - NORDIC HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH02P3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-PORT-OF-LOADING       PIC X(5).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-INSURED-NAME          PIC X(60).
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-FILLER          PIC X(31).
