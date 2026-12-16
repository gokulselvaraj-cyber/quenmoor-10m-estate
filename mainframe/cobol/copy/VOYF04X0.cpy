      * ==================================================================
      * COPYBOOK : VOYF04X0 - LEVANT FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF04X0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(10).
           05  VOYF-EXPIRY-DATE           PIC 9(8).
           05  VOYF-EXPIRY-DATE-R REDEFINES VOYF-EXPIRY-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYF-CARGO-CLASS           PIC X(4).
           05  VOYF-CONTACT-EMAIL         PIC X(80).
           05  VOYF-PRIORITY              PIC S9(9) COMP.
           05  VOYF-CREATED-BY            PIC X(12).
           05  VOYF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYF-FILLER          PIC X(28).
