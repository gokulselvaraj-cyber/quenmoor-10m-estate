      * ==================================================================
      * COPYBOOK : BORT06KX - AMER1TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT06KX.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(12).
           05  BORT-CANCELLED-FLAG        PIC X.
           05  BORT-SURVEYOR-REF          PIC X(12).
           05  BORT-INSURED-NAME          PIC X(60).
           05  BORT-CONTACT-EMAIL         PIC X(80).
           05  BORT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORT-CURRENCY-CODE         PIC X(3).
           05  BORT-FILLER          PIC X(25).
