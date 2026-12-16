      * ==================================================================
      * COPYBOOK : MANR04BB - BALTIC REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR04BB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(12).
           05  MANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANR-LINE-COUNT            PIC S9(9) COMP.
           05  MANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANR-VOYAGE-REF            PIC X(16).
           05  MANR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANR-PORT-OF-LOADING       PIC X(5).
           05  MANR-EXPIRY-DATE           PIC 9(8).
           05  MANR-EXPIRY-DATE-R REDEFINES MANR-EXPIRY-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANR-PORT-OF-DISCHARGE     PIC X(5).
           05  MANR-CREATED-BY            PIC X(12).
           05  MANR-FILLER          PIC X(39).
