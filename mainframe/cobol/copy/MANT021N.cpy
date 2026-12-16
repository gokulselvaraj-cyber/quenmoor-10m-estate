      * ==================================================================
      * COPYBOOK : MANT021N - AMER TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT021N.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-CONTACT-EMAIL         PIC X(80).
           05  MANT-SETTLEMENT-DATE       PIC 9(8).
           05  MANT-SETTLEMENT-DATE-R REDEFINES MANT-SETTLEMENT-DATE.
               10  MANT-YYYY  PIC 9(4).
               10  MANT-MM    PIC 99.
               10  MANT-DD    PIC 99.
           05  MANT-INSURED-NAME          PIC X(60).
           05  MANT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANT-BROKER-REF            PIC X(14).
           05  MANT-VOYAGE-REF            PIC X(16).
           05  MANT-UPDATED-TS            PIC X(26).
           05  MANT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANT-FILLER          PIC X(27).
