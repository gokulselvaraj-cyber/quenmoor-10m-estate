      * ==================================================================
      * COPYBOOK : INSO04TR - LEVANT OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO04TR.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-REMARKS               PIC X(120).
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-SETTLEMENT-DATE       PIC 9(8).
           05  INSO-SETTLEMENT-DATE-R REDEFINES INSO-SETTLEMENT-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-FILLER          PIC X(31).
