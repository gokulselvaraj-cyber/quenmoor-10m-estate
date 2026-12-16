      * ==================================================================
      * COPYBOOK : BORO03ZL - BALTIC OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO03ZL.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(10).
           05  BORO-CURRENCY-CODE         PIC X(3).
           05  BORO-SURVEYOR-REF          PIC X(12).
           05  BORO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORO-EFFECTIVE-DATE        PIC 9(8).
           05  BORO-EFFECTIVE-DATE-R REDEFINES BORO-EFFECTIVE-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-PORT-OF-LOADING       PIC X(5).
           05  BORO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORO-CREATED-BY            PIC X(12).
           05  BORO-INSURED-NAME          PIC X(60).
           05  BORO-BROKER-REF            PIC X(14).
           05  BORO-CANCELLED-FLAG        PIC X.
           05  BORO-FILLER          PIC X(25).
