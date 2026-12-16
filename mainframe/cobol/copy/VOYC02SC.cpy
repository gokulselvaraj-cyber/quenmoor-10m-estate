      * ==================================================================
      * COPYBOOK : VOYC02SC - IBERIA CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC02SC.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(10).
           05  VOYC-TREATY-REF            PIC X(12).
           05  VOYC-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYC-CONTACT-EMAIL         PIC X(80).
           05  VOYC-EXPIRY-DATE           PIC 9(8).
           05  VOYC-EXPIRY-DATE-R REDEFINES VOYC-EXPIRY-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-PRIORITY              PIC S9(9) COMP.
           05  VOYC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYC-FILLER          PIC X(28).
