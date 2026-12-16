      * ==================================================================
      * COPYBOOK : PERM048J - BALTIC MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM048J.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(12).
           05  PERM-CARGO-CLASS           PIC X(4).
           05  PERM-SETTLEMENT-DATE       PIC 9(8).
           05  PERM-SETTLEMENT-DATE-R REDEFINES PERM-SETTLEMENT-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-QUANTITY              PIC S9(9) COMP.
           05  PERM-CONTACT-EMAIL         PIC X(80).
           05  PERM-EFFECTIVE-DATE        PIC 9(8).
           05  PERM-EFFECTIVE-DATE-R REDEFINES PERM-EFFECTIVE-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-CANCELLED-FLAG        PIC X.
           05  PERM-PORT-OF-DISCHARGE     PIC X(5).
           05  PERM-FILLER          PIC X(35).
