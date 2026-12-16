      * ==================================================================
      * COPYBOOK : PAYT0554 - EMEA1TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT0554.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(12).
           05  PAYT-QUANTITY              PIC S9(9) COMP.
           05  PAYT-TREATY-REF            PIC X(12).
           05  PAYT-LINE-COUNT            PIC S9(9) COMP.
           05  PAYT-LIEN-FLAG             PIC X.
           05  PAYT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYT-SETTLEMENT-DATE       PIC 9(8).
           05  PAYT-SETTLEMENT-DATE-R REDEFINES PAYT-SETTLEMENT-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-STATUS-CODE           PIC X(3).
           05  PAYT-FILLER          PIC X(32).
