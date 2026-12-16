      * ==================================================================
      * COPYBOOK : ADJH07RE - IBERIA1HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH07RE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(16).
           05  ADJH-CREATED-BY            PIC X(12).
           05  ADJH-EXPIRY-DATE           PIC 9(8).
           05  ADJH-EXPIRY-DATE-R REDEFINES ADJH-EXPIRY-DATE.
               10  ADJH-YYYY  PIC 9(4).
               10  ADJH-MM    PIC 99.
               10  ADJH-DD    PIC 99.
           05  ADJH-LINE-COUNT            PIC S9(9) COMP.
           05  ADJH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJH-CARGO-CLASS           PIC X(4).
           05  ADJH-BROKER-REF            PIC X(14).
           05  ADJH-CONTACT-EMAIL         PIC X(80).
           05  ADJH-FILLER          PIC X(18).
