      * ==================================================================
      * COPYBOOK : PREH035T - IBERIA HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH035T.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(12).
           05  PREH-REMARKS               PIC X(120).
           05  PREH-BROKER-REF            PIC X(14).
           05  PREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREH-APPROVED-FLAG         PIC X.
           05  PREH-LIEN-FLAG             PIC X.
           05  PREH-SURVEYOR-REF          PIC X(12).
           05  PREH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREH-FILLER          PIC X(33).
