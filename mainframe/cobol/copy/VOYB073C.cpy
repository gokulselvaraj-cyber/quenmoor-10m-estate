      * ==================================================================
      * COPYBOOK : VOYB073C - NORDIC1BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB073C.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(10).
           05  VOYB-LINE-COUNT            PIC S9(9) COMP.
           05  VOYB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYB-CONTACT-EMAIL         PIC X(80).
           05  VOYB-COUNTRY-CODE          PIC X(2).
           05  VOYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYB-CREATED-TS            PIC X(26).
           05  VOYB-EXPIRY-DATE           PIC 9(8).
           05  VOYB-EXPIRY-DATE-R REDEFINES VOYB-EXPIRY-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-FILLER          PIC X(16).
