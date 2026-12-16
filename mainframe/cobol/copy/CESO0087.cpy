      * ==================================================================
      * COPYBOOK : CESO0087 - OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO0087.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(16).
           05  CESO-VOYAGE-REF            PIC X(16).
           05  CESO-SURVEYOR-REF          PIC X(12).
           05  CESO-INSURED-NAME          PIC X(60).
           05  CESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESO-CREATED-BY            PIC X(12).
           05  CESO-APPROVED-FLAG         PIC X.
           05  CESO-EFFECTIVE-DATE        PIC 9(8).
           05  CESO-EFFECTIVE-DATE-R REDEFINES CESO-EFFECTIVE-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-VESSEL-NAME           PIC X(40).
           05  CESO-FILLER          PIC X(23).
