      * ==================================================================
      * COPYBOOK : CONI06XA - NORDIC1INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI06XA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(16).
           05  CONI-APPROVED-FLAG         PIC X.
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-BROKER-REF            PIC X(14).
           05  CONI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONI-SETTLEMENT-DATE       PIC 9(8).
           05  CONI-SETTLEMENT-DATE-R REDEFINES CONI-SETTLEMENT-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONI-FILLER          PIC X(38).
