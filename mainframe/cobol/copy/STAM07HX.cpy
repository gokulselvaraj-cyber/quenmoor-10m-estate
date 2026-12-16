      * ==================================================================
      * COPYBOOK : STAM07HX - IBERIA1MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM07HX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(16).
           05  STAM-PORT-OF-LOADING       PIC X(5).
           05  STAM-CONTACT-EMAIL         PIC X(80).
           05  STAM-COUNTRY-CODE          PIC X(2).
           05  STAM-CREATED-TS            PIC X(26).
           05  STAM-EXPIRY-DATE           PIC 9(8).
           05  STAM-EXPIRY-DATE-R REDEFINES STAM-EXPIRY-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-PRIORITY              PIC S9(9) COMP.
           05  STAM-CANCELLED-FLAG        PIC X.
           05  STAM-LIEN-FLAG             PIC X.
           05  STAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAM-FILLER          PIC X(37).
