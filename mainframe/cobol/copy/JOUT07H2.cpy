      * ==================================================================
      * COPYBOOK : JOUT07H2 - IBERIA1TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT07H2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-COUNTRY-CODE          PIC X(2).
           05  JOUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUT-PRIORITY              PIC S9(9) COMP.
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUT-PORT-OF-LOADING       PIC X(5).
           05  JOUT-LIEN-FLAG             PIC X.
           05  JOUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUT-VESSEL-NAME           PIC X(40).
           05  JOUT-CURRENCY-CODE         PIC X(3).
           05  JOUT-FILLER          PIC X(30).
