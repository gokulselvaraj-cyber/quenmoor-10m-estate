      * ==================================================================
      * COPYBOOK : BORB01O9 - AMER BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB01O9.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(12).
           05  BORB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORB-CURRENCY-CODE         PIC X(3).
           05  BORB-CONTACT-EMAIL         PIC X(80).
           05  BORB-PORT-OF-DISCHARGE     PIC X(5).
           05  BORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORB-COUNTRY-CODE          PIC X(2).
           05  BORB-VESSEL-NAME           PIC X(40).
           05  BORB-VOYAGE-REF            PIC X(16).
           05  BORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORB-PRIORITY              PIC S9(9) COMP.
           05  BORB-CARGO-CLASS           PIC X(4).
           05  BORB-EXPIRY-DATE           PIC 9(8).
           05  BORB-EXPIRY-DATE-R REDEFINES BORB-EXPIRY-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-FILLER          PIC X(25).
