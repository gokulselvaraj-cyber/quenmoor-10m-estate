      * ==================================================================
      * COPYBOOK : LIMP06UE - NORDIC1PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP06UE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(16).
           05  LIMP-CARGO-CLASS           PIC X(4).
           05  LIMP-CONTACT-EMAIL         PIC X(80).
           05  LIMP-REMARKS               PIC X(120).
           05  LIMP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMP-CREATED-BY            PIC X(12).
           05  LIMP-VESSEL-NAME           PIC X(40).
           05  LIMP-PRIORITY              PIC S9(9) COMP.
           05  LIMP-BROKER-REF            PIC X(14).
           05  LIMP-SETTLEMENT-DATE       PIC 9(8).
           05  LIMP-SETTLEMENT-DATE-R REDEFINES LIMP-SETTLEMENT-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-EFFECTIVE-DATE        PIC 9(8).
           05  LIMP-EFFECTIVE-DATE-R REDEFINES LIMP-EFFECTIVE-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-EXPIRY-DATE           PIC 9(8).
           05  LIMP-EXPIRY-DATE-R REDEFINES LIMP-EXPIRY-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-FILLER          PIC X(30).
