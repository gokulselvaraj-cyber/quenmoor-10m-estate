      * ==================================================================
      * COPYBOOK : EXCS0673 - AMER1STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS0673.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-LIEN-FLAG             PIC X.
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-FILLER          PIC X(31).
