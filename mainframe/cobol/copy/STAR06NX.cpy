      * ==================================================================
      * COPYBOOK : STAR06NX - AMER1REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR06NX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(10).
           05  STAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAR-CONTACT-EMAIL         PIC X(80).
           05  STAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAR-APPROVED-FLAG         PIC X.
           05  STAR-CANCELLED-FLAG        PIC X.
           05  STAR-PORT-OF-LOADING       PIC X(5).
           05  STAR-VESSEL-NAME           PIC X(40).
           05  STAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-COUNTRY-CODE          PIC X(2).
           05  STAR-FILLER          PIC X(37).
