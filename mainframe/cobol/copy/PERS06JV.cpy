      * ==================================================================
      * COPYBOOK : PERS06JV - AMER1STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS06JV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(16).
           05  PERS-CARGO-CLASS           PIC X(4).
           05  PERS-INSURED-NAME          PIC X(60).
           05  PERS-UPDATED-TS            PIC X(26).
           05  PERS-CURRENCY-CODE         PIC X(3).
           05  PERS-SETTLEMENT-DATE       PIC 9(8).
           05  PERS-SETTLEMENT-DATE-R REDEFINES PERS-SETTLEMENT-DATE.
               10  PERS-YYYY  PIC 9(4).
               10  PERS-MM    PIC 99.
               10  PERS-DD    PIC 99.
           05  PERS-SURVEYOR-REF          PIC X(12).
           05  PERS-PRIORITY              PIC S9(9) COMP.
           05  PERS-VESSEL-NAME           PIC X(40).
           05  PERS-BROKER-REF            PIC X(14).
           05  PERS-FILLER          PIC X(35).
