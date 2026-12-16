      * ==================================================================
      * COPYBOOK : COMB041I - BALTIC BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB041I.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(16).
           05  COMB-PRIORITY              PIC S9(9) COMP.
           05  COMB-UPDATED-TS            PIC X(26).
           05  COMB-CREATED-BY            PIC X(12).
           05  COMB-SURVEYOR-REF          PIC X(12).
           05  COMB-SETTLEMENT-DATE       PIC 9(8).
           05  COMB-SETTLEMENT-DATE-R REDEFINES COMB-SETTLEMENT-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-CURRENCY-CODE         PIC X(3).
           05  COMB-CANCELLED-FLAG        PIC X.
           05  COMB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMB-LIEN-FLAG             PIC X.
           05  COMB-EFFECTIVE-DATE        PIC 9(8).
           05  COMB-EFFECTIVE-DATE-R REDEFINES COMB-EFFECTIVE-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-INSURED-NAME          PIC X(60).
           05  COMB-VESSEL-NAME           PIC X(40).
           05  COMB-FILLER          PIC X(22).
