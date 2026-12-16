      * ==================================================================
      * COPYBOOK : JOUM06OQ - NORDIC1MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM06OQ.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(12).
           05  JOUM-CONTACT-EMAIL         PIC X(80).
           05  JOUM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUM-BROKER-REF            PIC X(14).
           05  JOUM-SETTLEMENT-DATE       PIC 9(8).
           05  JOUM-SETTLEMENT-DATE-R REDEFINES JOUM-SETTLEMENT-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-SURVEYOR-REF          PIC X(12).
           05  JOUM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUM-STATUS-CODE           PIC X(3).
           05  JOUM-QUANTITY              PIC S9(9) COMP.
           05  JOUM-CURRENCY-CODE         PIC X(3).
           05  JOUM-PERIL-CODE            PIC X(4).
           05  JOUM-VOYAGE-REF            PIC X(16).
           05  JOUM-LINE-COUNT            PIC S9(9) COMP.
           05  JOUM-FILLER          PIC X(18).
