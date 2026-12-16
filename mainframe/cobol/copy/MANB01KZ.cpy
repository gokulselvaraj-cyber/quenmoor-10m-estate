      * ==================================================================
      * COPYBOOK : MANB01KZ - APAC BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB01KZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(10).
           05  MANB-CONTACT-EMAIL         PIC X(80).
           05  MANB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANB-VOYAGE-REF            PIC X(16).
           05  MANB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANB-EXPIRY-DATE           PIC 9(8).
           05  MANB-EXPIRY-DATE-R REDEFINES MANB-EXPIRY-DATE.
               10  MANB-YYYY  PIC 9(4).
               10  MANB-MM    PIC 99.
               10  MANB-DD    PIC 99.
           05  MANB-FILLER          PIC X(27).
