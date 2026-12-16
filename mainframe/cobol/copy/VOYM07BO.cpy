      * ==================================================================
      * COPYBOOK : VOYM07BO - IBERIA1MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM07BO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(12).
           05  VOYM-CONTACT-EMAIL         PIC X(80).
           05  VOYM-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYM-CURRENCY-CODE         PIC X(3).
           05  VOYM-EXPIRY-DATE           PIC 9(8).
           05  VOYM-EXPIRY-DATE-R REDEFINES VOYM-EXPIRY-DATE.
               10  VOYM-YYYY  PIC 9(4).
               10  VOYM-MM    PIC 99.
               10  VOYM-DD    PIC 99.
           05  VOYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-BROKER-REF            PIC X(14).
           05  VOYM-SETTLEMENT-DATE       PIC 9(8).
           05  VOYM-SETTLEMENT-DATE-R REDEFINES VOYM-SETTLEMENT-DATE.
               10  VOYM-YYYY  PIC 9(4).
               10  VOYM-MM    PIC 99.
               10  VOYM-DD    PIC 99.
           05  VOYM-VOYAGE-REF            PIC X(16).
           05  VOYM-CARGO-CLASS           PIC X(4).
           05  VOYM-STATUS-CODE           PIC X(3).
           05  VOYM-TREATY-REF            PIC X(12).
           05  VOYM-LINE-COUNT            PIC S9(9) COMP.
           05  VOYM-FILLER          PIC X(28).
