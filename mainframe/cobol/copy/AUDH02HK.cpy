      * ==================================================================
      * COPYBOOK : AUDH02HK - NORDIC HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH02HK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(10).
           05  AUDH-CREATED-BY            PIC X(12).
           05  AUDH-SURVEYOR-REF          PIC X(12).
           05  AUDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDH-EFFECTIVE-DATE        PIC 9(8).
           05  AUDH-EFFECTIVE-DATE-R REDEFINES AUDH-EFFECTIVE-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-SETTLEMENT-DATE       PIC 9(8).
           05  AUDH-SETTLEMENT-DATE-R REDEFINES AUDH-SETTLEMENT-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-CONTACT-EMAIL         PIC X(80).
           05  AUDH-INSURED-NAME          PIC X(60).
           05  AUDH-PORT-OF-LOADING       PIC X(5).
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-LINE-COUNT            PIC S9(9) COMP.
           05  AUDH-BROKER-REF            PIC X(14).
           05  AUDH-FILLER          PIC X(24).
