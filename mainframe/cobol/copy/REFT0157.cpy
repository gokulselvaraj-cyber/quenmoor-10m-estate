      * ==================================================================
      * COPYBOOK : REFT0157 - APAC TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT0157.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(12).
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-CREATED-BY            PIC X(12).
           05  REFT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFT-LINE-COUNT            PIC S9(9) COMP.
           05  REFT-STATUS-CODE           PIC X(3).
           05  REFT-EFFECTIVE-DATE        PIC 9(8).
           05  REFT-EFFECTIVE-DATE-R REDEFINES REFT-EFFECTIVE-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFT-FILLER          PIC X(35).
