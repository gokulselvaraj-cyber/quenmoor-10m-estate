      * ==================================================================
      * COPYBOOK : TREH06CK - AMER1HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH06CK.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(10).
           05  TREH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREH-CREATED-TS            PIC X(26).
           05  TREH-UPDATED-TS            PIC X(26).
           05  TREH-CURRENCY-CODE         PIC X(3).
           05  TREH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREH-QUANTITY              PIC S9(9) COMP.
           05  TREH-LINE-COUNT            PIC S9(9) COMP.
           05  TREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREH-APPROVED-FLAG         PIC X.
           05  TREH-FILLER          PIC X(36).
