      * ==================================================================
      * COPYBOOK : CESL03VV - GULF LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL03VV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(10).
           05  CESL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESL-CARGO-CLASS           PIC X(4).
           05  CESL-PORT-OF-DISCHARGE     PIC X(5).
           05  CESL-CREATED-BY            PIC X(12).
           05  CESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESL-EFFECTIVE-DATE        PIC 9(8).
           05  CESL-EFFECTIVE-DATE-R REDEFINES CESL-EFFECTIVE-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-SURVEYOR-REF          PIC X(12).
           05  CESL-LIEN-FLAG             PIC X.
           05  CESL-TREATY-REF            PIC X(12).
           05  CESL-FILLER          PIC X(35).
