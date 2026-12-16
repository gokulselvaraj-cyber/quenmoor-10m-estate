      * ==================================================================
      * COPYBOOK : VOYM067O - AMER1MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM067O.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(12).
           05  VOYM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYM-LINE-COUNT            PIC S9(9) COMP.
           05  VOYM-PERIL-CODE            PIC X(4).
           05  VOYM-COUNTRY-CODE          PIC X(2).
           05  VOYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-QUANTITY              PIC S9(9) COMP.
           05  VOYM-STATUS-CODE           PIC X(3).
           05  VOYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYM-LIEN-FLAG             PIC X.
           05  VOYM-CREATED-TS            PIC X(26).
           05  VOYM-TREATY-REF            PIC X(12).
           05  VOYM-FILLER          PIC X(28).
