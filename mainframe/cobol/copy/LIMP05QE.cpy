      * ==================================================================
      * COPYBOOK : LIMP05QE - APAC1PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP05QE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(16).
           05  LIMP-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMP-INSURED-NAME          PIC X(60).
           05  LIMP-SETTLEMENT-DATE       PIC 9(8).
           05  LIMP-SETTLEMENT-DATE-R REDEFINES LIMP-SETTLEMENT-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMP-CREATED-BY            PIC X(12).
           05  LIMP-PORT-OF-LOADING       PIC X(5).
           05  LIMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMP-CONTACT-EMAIL         PIC X(80).
           05  LIMP-FILLER          PIC X(30).
