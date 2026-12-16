      * ==================================================================
      * COPYBOOK : AUDR05L8 - APAC1REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR05L8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(10).
           05  AUDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDR-SURVEYOR-REF          PIC X(12).
           05  AUDR-EXPIRY-DATE           PIC 9(8).
           05  AUDR-EXPIRY-DATE-R REDEFINES AUDR-EXPIRY-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDR-STATUS-CODE           PIC X(3).
           05  AUDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDR-LIEN-FLAG             PIC X.
           05  AUDR-CURRENCY-CODE         PIC X(3).
           05  AUDR-QUANTITY              PIC S9(9) COMP.
           05  AUDR-FILLER          PIC X(36).
