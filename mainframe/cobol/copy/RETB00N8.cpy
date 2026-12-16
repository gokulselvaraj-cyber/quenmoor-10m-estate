      * ==================================================================
      * COPYBOOK : RETB00N8 - EMEA BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB00N8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(12).
           05  RETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETB-COUNTRY-CODE          PIC X(2).
           05  RETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETB-EXPIRY-DATE           PIC 9(8).
           05  RETB-EXPIRY-DATE-R REDEFINES RETB-EXPIRY-DATE.
               10  RETB-YYYY  PIC 9(4).
               10  RETB-MM    PIC 99.
               10  RETB-DD    PIC 99.
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-UPDATED-TS            PIC X(26).
           05  RETB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-QUANTITY              PIC S9(9) COMP.
           05  RETB-LINE-COUNT            PIC S9(9) COMP.
           05  RETB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETB-CONTACT-EMAIL         PIC X(80).
           05  RETB-FILLER          PIC X(36).
