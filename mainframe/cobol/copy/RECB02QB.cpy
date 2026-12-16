      * ==================================================================
      * COPYBOOK : RECB02QB - NORDIC BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB02QB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-LINE-COUNT            PIC S9(9) COMP.
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-TREATY-REF            PIC X(12).
           05  RECB-COUNTRY-CODE          PIC X(2).
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECB-FILLER          PIC X(27).
