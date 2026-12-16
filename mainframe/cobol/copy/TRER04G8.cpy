      * ==================================================================
      * COPYBOOK : TRER04G8 - LEVANT REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER04G8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(16).
           05  TRER-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRER-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRER-QUANTITY              PIC S9(9) COMP.
           05  TRER-PORT-OF-LOADING       PIC X(5).
           05  TRER-APPROVED-FLAG         PIC X.
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-CREATED-BY            PIC X(12).
           05  TRER-EFFECTIVE-DATE        PIC 9(8).
           05  TRER-EFFECTIVE-DATE-R REDEFINES TRER-EFFECTIVE-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-VOYAGE-REF            PIC X(16).
           05  TRER-CANCELLED-FLAG        PIC X.
           05  TRER-PORT-OF-DISCHARGE     PIC X(5).
           05  TRER-FILLER          PIC X(24).
