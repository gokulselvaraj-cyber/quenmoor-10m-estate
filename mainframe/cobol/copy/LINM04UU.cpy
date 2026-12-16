      * ==================================================================
      * COPYBOOK : LINM04UU - LEVANT MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM04UU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(12).
           05  LINM-CANCELLED-FLAG        PIC X.
           05  LINM-PERIL-CODE            PIC X(4).
           05  LINM-QUANTITY              PIC S9(9) COMP.
           05  LINM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-EFFECTIVE-DATE        PIC 9(8).
           05  LINM-EFFECTIVE-DATE-R REDEFINES LINM-EFFECTIVE-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINM-VESSEL-NAME           PIC X(40).
           05  LINM-APPROVED-FLAG         PIC X.
           05  LINM-FILLER          PIC X(22).
