      * ==================================================================
      * COPYBOOK : PORS00NQ - EMEA STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS00NQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(12).
           05  PORS-CREATED-TS            PIC X(26).
           05  PORS-SETTLEMENT-DATE       PIC 9(8).
           05  PORS-SETTLEMENT-DATE-R REDEFINES PORS-SETTLEMENT-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORS-CONTACT-EMAIL         PIC X(80).
           05  PORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORS-PRIORITY              PIC S9(9) COMP.
           05  PORS-PORT-OF-LOADING       PIC X(5).
           05  PORS-COUNTRY-CODE          PIC X(2).
           05  PORS-FILLER          PIC X(30).
