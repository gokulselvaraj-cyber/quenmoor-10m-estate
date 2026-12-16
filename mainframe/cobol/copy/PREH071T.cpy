      * ==================================================================
      * COPYBOOK : PREH071T - NORDIC1HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH071T.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(16).
           05  PREH-APPROVED-FLAG         PIC X.
           05  PREH-CURRENCY-CODE         PIC X(3).
           05  PREH-PORT-OF-DISCHARGE     PIC X(5).
           05  PREH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREH-LINE-COUNT            PIC S9(9) COMP.
           05  PREH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREH-INSURED-NAME          PIC X(60).
           05  PREH-VESSEL-NAME           PIC X(40).
           05  PREH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREH-SURVEYOR-REF          PIC X(12).
           05  PREH-CREATED-BY            PIC X(12).
           05  PREH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREH-FILLER          PIC X(33).
