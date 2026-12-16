      * ==================================================================
      * COPYBOOK : ENDL079T - IBERIA1LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL079T.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(10).
           05  ENDL-PRIORITY              PIC S9(9) COMP.
           05  ENDL-TREATY-REF            PIC X(12).
           05  ENDL-SURVEYOR-REF          PIC X(12).
           05  ENDL-EFFECTIVE-DATE        PIC 9(8).
           05  ENDL-EFFECTIVE-DATE-R REDEFINES ENDL-EFFECTIVE-DATE.
               10  ENDL-YYYY  PIC 9(4).
               10  ENDL-MM    PIC 99.
               10  ENDL-DD    PIC 99.
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDL-FILLER          PIC X(33).
