      * ==================================================================
      * COPYBOOK : SURF05UG - APAC1FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF05UG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(12).
           05  SURF-PORT-OF-DISCHARGE     PIC X(5).
           05  SURF-VOYAGE-REF            PIC X(16).
           05  SURF-SETTLEMENT-DATE       PIC 9(8).
           05  SURF-SETTLEMENT-DATE-R REDEFINES SURF-SETTLEMENT-DATE.
               10  SURF-YYYY  PIC 9(4).
               10  SURF-MM    PIC 99.
               10  SURF-DD    PIC 99.
           05  SURF-COUNTRY-CODE          PIC X(2).
           05  SURF-UPDATED-TS            PIC X(26).
           05  SURF-PRIORITY              PIC S9(9) COMP.
           05  SURF-CONTACT-EMAIL         PIC X(80).
           05  SURF-BROKER-REF            PIC X(14).
           05  SURF-STATUS-CODE           PIC X(3).
           05  SURF-CARGO-CLASS           PIC X(4).
           05  SURF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURF-FILLER          PIC X(32).
