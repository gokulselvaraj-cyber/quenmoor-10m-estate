      * ==================================================================
      * COPYBOOK : RESP01L7 - APAC PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP01L7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(10).
           05  RESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESP-PORT-OF-LOADING       PIC X(5).
           05  RESP-LINE-COUNT            PIC S9(9) COMP.
           05  RESP-INSURED-NAME          PIC X(60).
           05  RESP-SURVEYOR-REF          PIC X(12).
           05  RESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESP-COUNTRY-CODE          PIC X(2).
           05  RESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESP-EFFECTIVE-DATE        PIC 9(8).
           05  RESP-EFFECTIVE-DATE-R REDEFINES RESP-EFFECTIVE-DATE.
               10  RESP-YYYY  PIC 9(4).
               10  RESP-MM    PIC 99.
               10  RESP-DD    PIC 99.
           05  RESP-APPROVED-FLAG         PIC X.
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-VESSEL-NAME           PIC X(40).
           05  RESP-FILLER          PIC X(35).
