      * ==================================================================
      * COPYBOOK : EXCM03BR - IBERIA MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM03BR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-BROKER-REF            PIC X(14).
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-CREATED-TS            PIC X(26).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-FILLER          PIC X(31).
