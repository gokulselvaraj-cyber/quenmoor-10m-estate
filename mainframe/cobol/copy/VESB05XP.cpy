      * ==================================================================
      * COPYBOOK : VESB05XP - APAC1BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB05XP.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(12).
           05  VESB-CREATED-BY            PIC X(12).
           05  VESB-EXPIRY-DATE           PIC 9(8).
           05  VESB-EXPIRY-DATE-R REDEFINES VESB-EXPIRY-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-VOYAGE-REF            PIC X(16).
           05  VESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-CONTACT-EMAIL         PIC X(80).
           05  VESB-CARGO-CLASS           PIC X(4).
           05  VESB-VESSEL-NAME           PIC X(40).
           05  VESB-QUANTITY              PIC S9(9) COMP.
           05  VESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-PORT-OF-LOADING       PIC X(5).
           05  VESB-TREATY-REF            PIC X(12).
           05  VESB-FILLER          PIC X(29).
