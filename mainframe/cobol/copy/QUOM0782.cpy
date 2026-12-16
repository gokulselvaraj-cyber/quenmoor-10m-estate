      * ==================================================================
      * COPYBOOK : QUOM0782 - IBERIA1MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM0782.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(12).
           05  QUOM-STATUS-CODE           PIC X(3).
           05  QUOM-LIEN-FLAG             PIC X.
           05  QUOM-COUNTRY-CODE          PIC X(2).
           05  QUOM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOM-QUANTITY              PIC S9(9) COMP.
           05  QUOM-CURRENCY-CODE         PIC X(3).
           05  QUOM-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOM-FILLER          PIC X(18).
