      * ==================================================================
      * COPYBOOK : ALLB04ZY - LEVANT BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB04ZY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-CREATED-TS            PIC X(26).
           05  ALLB-APPROVED-FLAG         PIC X.
           05  ALLB-EFFECTIVE-DATE        PIC 9(8).
           05  ALLB-EFFECTIVE-DATE-R REDEFINES ALLB-EFFECTIVE-DATE.
               10  ALLB-YYYY  PIC 9(4).
               10  ALLB-MM    PIC 99.
               10  ALLB-DD    PIC 99.
           05  ALLB-COUNTRY-CODE          PIC X(2).
           05  ALLB-LINE-COUNT            PIC S9(9) COMP.
           05  ALLB-VESSEL-NAME           PIC X(40).
           05  ALLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLB-CANCELLED-FLAG        PIC X.
           05  ALLB-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLB-FILLER          PIC X(38).
