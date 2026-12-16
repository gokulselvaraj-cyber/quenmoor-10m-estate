      * ==================================================================
      * COPYBOOK : EXPI05V9 - APAC1INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI05V9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(16).
           05  EXPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-LIEN-FLAG             PIC X.
           05  EXPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPI-PRIORITY              PIC S9(9) COMP.
           05  EXPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPI-PERIL-CODE            PIC X(4).
           05  EXPI-CREATED-BY            PIC X(12).
           05  EXPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPI-FILLER          PIC X(37).
