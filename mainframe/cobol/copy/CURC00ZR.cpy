      * ==================================================================
      * COPYBOOK : CURC00ZR - EMEA CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC00ZR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(10).
           05  CURC-UPDATED-TS            PIC X(26).
           05  CURC-VESSEL-NAME           PIC X(40).
           05  CURC-CONTACT-EMAIL         PIC X(80).
           05  CURC-COUNTRY-CODE          PIC X(2).
           05  CURC-QUANTITY              PIC S9(9) COMP.
           05  CURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-VOYAGE-REF            PIC X(16).
           05  CURC-FILLER          PIC X(31).
