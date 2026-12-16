      * ==================================================================
      * COPYBOOK : LINM00YU - EMEA MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM00YU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(12).
           05  LINM-BROKER-REF            PIC X(14).
           05  LINM-CREATED-BY            PIC X(12).
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-SETTLEMENT-DATE       PIC 9(8).
           05  LINM-SETTLEMENT-DATE-R REDEFINES LINM-SETTLEMENT-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-QUANTITY              PIC S9(9) COMP.
           05  LINM-PERIL-CODE            PIC X(4).
           05  LINM-CANCELLED-FLAG        PIC X.
           05  LINM-INSURED-NAME          PIC X(60).
           05  LINM-LIEN-FLAG             PIC X.
           05  LINM-FILLER          PIC X(22).
