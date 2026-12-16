      * ==================================================================
      * COPYBOOK : TREH008K - HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH008K.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(10).
           05  TREH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREH-SETTLEMENT-DATE       PIC 9(8).
           05  TREH-SETTLEMENT-DATE-R REDEFINES TREH-SETTLEMENT-DATE.
               10  TREH-YYYY  PIC 9(4).
               10  TREH-MM    PIC 99.
               10  TREH-DD    PIC 99.
           05  TREH-PERIL-CODE            PIC X(4).
           05  TREH-PORT-OF-LOADING       PIC X(5).
           05  TREH-INSURED-NAME          PIC X(60).
           05  TREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREH-APPROVED-FLAG         PIC X.
           05  TREH-FILLER          PIC X(36).
