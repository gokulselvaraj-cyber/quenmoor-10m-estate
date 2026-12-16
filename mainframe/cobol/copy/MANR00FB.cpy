      * ==================================================================
      * COPYBOOK : MANR00FB - REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR00FB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(16).
           05  MANR-CONTACT-EMAIL         PIC X(80).
           05  MANR-PRIORITY              PIC S9(9) COMP.
           05  MANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANR-SETTLEMENT-DATE       PIC 9(8).
           05  MANR-SETTLEMENT-DATE-R REDEFINES MANR-SETTLEMENT-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANR-VESSEL-NAME           PIC X(40).
           05  MANR-CANCELLED-FLAG        PIC X.
           05  MANR-FILLER          PIC X(39).
