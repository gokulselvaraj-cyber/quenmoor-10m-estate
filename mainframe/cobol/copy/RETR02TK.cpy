      * ==================================================================
      * COPYBOOK : RETR02TK - IBERIA REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR02TK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(12).
           05  RETR-PORT-OF-LOADING       PIC X(5).
           05  RETR-SETTLEMENT-DATE       PIC 9(8).
           05  RETR-SETTLEMENT-DATE-R REDEFINES RETR-SETTLEMENT-DATE.
               10  RETR-YYYY  PIC 9(4).
               10  RETR-MM    PIC 99.
               10  RETR-DD    PIC 99.
           05  RETR-CURRENCY-CODE         PIC X(3).
           05  RETR-CONTACT-EMAIL         PIC X(80).
           05  RETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETR-INSURED-NAME          PIC X(60).
           05  RETR-LINE-COUNT            PIC S9(9) COMP.
           05  RETR-LIEN-FLAG             PIC X.
           05  RETR-CARGO-CLASS           PIC X(4).
           05  RETR-FILLER          PIC X(24).
