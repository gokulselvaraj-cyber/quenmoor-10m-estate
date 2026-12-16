      * ==================================================================
      * COPYBOOK : COMH07K6 - IBERIA1HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH07K6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-LINE-COUNT            PIC S9(9) COMP.
           05  COMH-UPDATED-TS            PIC X(26).
           05  COMH-CONTACT-EMAIL         PIC X(80).
           05  COMH-CREATED-TS            PIC X(26).
           05  COMH-CANCELLED-FLAG        PIC X.
           05  COMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMH-CREATED-BY            PIC X(12).
           05  COMH-VOYAGE-REF            PIC X(16).
           05  COMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMH-APPROVED-FLAG         PIC X.
           05  COMH-EFFECTIVE-DATE        PIC 9(8).
           05  COMH-EFFECTIVE-DATE-R REDEFINES COMH-EFFECTIVE-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-FILLER          PIC X(22).
