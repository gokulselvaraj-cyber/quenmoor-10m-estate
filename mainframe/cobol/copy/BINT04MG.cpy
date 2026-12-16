      * ==================================================================
      * COPYBOOK : BINT04MG - LEVANT TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT04MG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(10).
           05  BINT-PRIORITY              PIC S9(9) COMP.
           05  BINT-BROKER-REF            PIC X(14).
           05  BINT-LINE-COUNT            PIC S9(9) COMP.
           05  BINT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINT-VESSEL-NAME           PIC X(40).
           05  BINT-CURRENCY-CODE         PIC X(3).
           05  BINT-INSURED-NAME          PIC X(60).
           05  BINT-LIEN-FLAG             PIC X.
           05  BINT-FILLER          PIC X(32).
