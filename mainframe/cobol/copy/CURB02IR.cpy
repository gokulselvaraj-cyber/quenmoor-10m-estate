      * ==================================================================
      * COPYBOOK : CURB02IR - NORDIC BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB02IR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(16).
           05  CURB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURB-PORT-OF-DISCHARGE     PIC X(5).
           05  CURB-CREATED-BY            PIC X(12).
           05  CURB-CONTACT-EMAIL         PIC X(80).
           05  CURB-INSURED-NAME          PIC X(60).
           05  CURB-PERIL-CODE            PIC X(4).
           05  CURB-EXPIRY-DATE           PIC 9(8).
           05  CURB-EXPIRY-DATE-R REDEFINES CURB-EXPIRY-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-STATUS-CODE           PIC X(3).
           05  CURB-LINE-COUNT            PIC S9(9) COMP.
           05  CURB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURB-FILLER          PIC X(19).
