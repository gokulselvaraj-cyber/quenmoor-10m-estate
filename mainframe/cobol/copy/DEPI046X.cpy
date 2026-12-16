      * ==================================================================
      * COPYBOOK : DEPI046X - BALTIC INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI046X.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-INSURED-NAME          PIC X(60).
           05  DEPI-CONTACT-EMAIL         PIC X(80).
           05  DEPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPI-CREATED-BY            PIC X(12).
           05  DEPI-EXPIRY-DATE           PIC 9(8).
           05  DEPI-EXPIRY-DATE-R REDEFINES DEPI-EXPIRY-DATE.
               10  DEPI-YYYY  PIC 9(4).
               10  DEPI-MM    PIC 99.
               10  DEPI-DD    PIC 99.
           05  DEPI-PORT-OF-LOADING       PIC X(5).
           05  DEPI-FILLER          PIC X(25).
