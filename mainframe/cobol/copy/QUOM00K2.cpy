      * ==================================================================
      * COPYBOOK : QUOM00K2 - EMEA MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM00K2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(10).
           05  QUOM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOM-INSURED-NAME          PIC X(60).
           05  QUOM-PRIORITY              PIC S9(9) COMP.
           05  QUOM-PORT-OF-LOADING       PIC X(5).
           05  QUOM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOM-VOYAGE-REF            PIC X(16).
           05  QUOM-EXPIRY-DATE           PIC 9(8).
           05  QUOM-EXPIRY-DATE-R REDEFINES QUOM-EXPIRY-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOM-QUANTITY              PIC S9(9) COMP.
           05  QUOM-BROKER-REF            PIC X(14).
           05  QUOM-FILLER          PIC X(18).
