      * ==================================================================
      * COPYBOOK : COMT07A6 - IBERIA1TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT07A6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(10).
           05  COMT-PORT-OF-LOADING       PIC X(5).
           05  COMT-EXPIRY-DATE           PIC 9(8).
           05  COMT-EXPIRY-DATE-R REDEFINES COMT-EXPIRY-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-CURRENCY-CODE         PIC X(3).
           05  COMT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMT-SURVEYOR-REF          PIC X(12).
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-CONTACT-EMAIL         PIC X(80).
           05  COMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMT-FILLER          PIC X(22).
