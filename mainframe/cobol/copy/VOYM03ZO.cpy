      * ==================================================================
      * COPYBOOK : VOYM03ZO - BALTIC MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM03ZO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(10).
           05  VOYM-VOYAGE-REF            PIC X(16).
           05  VOYM-COUNTRY-CODE          PIC X(2).
           05  VOYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-PORT-OF-LOADING       PIC X(5).
           05  VOYM-CURRENCY-CODE         PIC X(3).
           05  VOYM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYM-CREATED-TS            PIC X(26).
           05  VOYM-LIEN-FLAG             PIC X.
           05  VOYM-QUANTITY              PIC S9(9) COMP.
           05  VOYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYM-FILLER          PIC X(28).
