      * ==================================================================
      * COPYBOOK : QUOM02S2 - IBERIA MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM02S2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(16).
           05  QUOM-LIEN-FLAG             PIC X.
           05  QUOM-PORT-OF-LOADING       PIC X(5).
           05  QUOM-CURRENCY-CODE         PIC X(3).
           05  QUOM-QUANTITY              PIC S9(9) COMP.
           05  QUOM-CANCELLED-FLAG        PIC X.
           05  QUOM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOM-EFFECTIVE-DATE        PIC 9(8).
           05  QUOM-EFFECTIVE-DATE-R REDEFINES QUOM-EFFECTIVE-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-TREATY-REF            PIC X(12).
           05  QUOM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOM-VOYAGE-REF            PIC X(16).
           05  QUOM-FILLER          PIC X(18).
