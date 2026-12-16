      * ==================================================================
      * COPYBOOK : VOYP030O - IBERIA PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP030O.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(16).
           05  VOYP-LIEN-FLAG             PIC X.
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-TREATY-REF            PIC X(12).
           05  VOYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYP-QUANTITY              PIC S9(9) COMP.
           05  VOYP-APPROVED-FLAG         PIC X.
           05  VOYP-SETTLEMENT-DATE       PIC 9(8).
           05  VOYP-SETTLEMENT-DATE-R REDEFINES VOYP-SETTLEMENT-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-FILLER          PIC X(16).
