      * ==================================================================
      * COPYBOOK : BORO07BL - IBERIA1OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO07BL.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(10).
           05  BORO-UPDATED-TS            PIC X(26).
           05  BORO-INSURED-NAME          PIC X(60).
           05  BORO-CANCELLED-FLAG        PIC X.
           05  BORO-EFFECTIVE-DATE        PIC 9(8).
           05  BORO-EFFECTIVE-DATE-R REDEFINES BORO-EFFECTIVE-DATE.
               10  BORO-YYYY  PIC 9(4).
               10  BORO-MM    PIC 99.
               10  BORO-DD    PIC 99.
           05  BORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORO-LIEN-FLAG             PIC X.
           05  BORO-CREATED-BY            PIC X(12).
           05  BORO-FILLER          PIC X(25).
