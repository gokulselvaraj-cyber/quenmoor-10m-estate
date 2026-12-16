      * ==================================================================
      * COPYBOOK : COMP012U - EMEA PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP012U.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(10).
           05  COMP-COUNTRY-CODE          PIC X(2).
           05  COMP-TREATY-REF            PIC X(12).
           05  COMP-PORT-OF-DISCHARGE     PIC X(5).
           05  COMP-UPDATED-TS            PIC X(26).
           05  COMP-APPROVED-FLAG         PIC X.
           05  COMP-EXPIRY-DATE           PIC 9(8).
           05  COMP-EXPIRY-DATE-R REDEFINES COMP-EXPIRY-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-SURVEYOR-REF          PIC X(12).
           05  COMP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMP-LIEN-FLAG             PIC X.
           05  COMP-SETTLEMENT-DATE       PIC 9(8).
           05  COMP-SETTLEMENT-DATE-R REDEFINES COMP-SETTLEMENT-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-FILLER          PIC X(22).
