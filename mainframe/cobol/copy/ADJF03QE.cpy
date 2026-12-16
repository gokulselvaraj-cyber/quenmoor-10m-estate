      * ==================================================================
      * COPYBOOK : ADJF03QE - GULF FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF03QE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(12).
           05  ADJF-PORT-OF-LOADING       PIC X(5).
           05  ADJF-CANCELLED-FLAG        PIC X.
           05  ADJF-PRIORITY              PIC S9(9) COMP.
           05  ADJF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJF-CREATED-TS            PIC X(26).
           05  ADJF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJF-EXPIRY-DATE           PIC 9(8).
           05  ADJF-EXPIRY-DATE-R REDEFINES ADJF-EXPIRY-DATE.
               10  ADJF-YYYY  PIC 9(4).
               10  ADJF-MM    PIC 99.
               10  ADJF-DD    PIC 99.
           05  ADJF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJF-APPROVED-FLAG         PIC X.
           05  ADJF-LINE-COUNT            PIC S9(9) COMP.
           05  ADJF-CONTACT-EMAIL         PIC X(80).
           05  ADJF-SETTLEMENT-DATE       PIC 9(8).
           05  ADJF-SETTLEMENT-DATE-R REDEFINES ADJF-SETTLEMENT-DATE.
               10  ADJF-YYYY  PIC 9(4).
               10  ADJF-MM    PIC 99.
               10  ADJF-DD    PIC 99.
           05  ADJF-FILLER          PIC X(30).
