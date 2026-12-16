      * ==================================================================
      * COPYBOOK : LINM07MU - IBERIA1MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM07MU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(10).
           05  LINM-EFFECTIVE-DATE        PIC 9(8).
           05  LINM-EFFECTIVE-DATE-R REDEFINES LINM-EFFECTIVE-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-REMARKS               PIC X(120).
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-LIEN-FLAG             PIC X.
           05  LINM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-PORT-OF-LOADING       PIC X(5).
           05  LINM-SURVEYOR-REF          PIC X(12).
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-FILLER          PIC X(22).
