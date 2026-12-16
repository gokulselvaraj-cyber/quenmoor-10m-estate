      * ==================================================================
      * COPYBOOK : HOLI06VN - NORDIC1INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI06VN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(10).
           05  HOLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-APPROVED-FLAG         PIC X.
           05  HOLI-VOYAGE-REF            PIC X(16).
           05  HOLI-SETTLEMENT-DATE       PIC 9(8).
           05  HOLI-SETTLEMENT-DATE-R REDEFINES HOLI-SETTLEMENT-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLI-SURVEYOR-REF          PIC X(12).
           05  HOLI-CONTACT-EMAIL         PIC X(80).
           05  HOLI-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLI-FILLER          PIC X(27).
