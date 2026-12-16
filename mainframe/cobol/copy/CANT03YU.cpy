      * ==================================================================
      * COPYBOOK : CANT03YU - BALTIC TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT03YU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(16).
           05  CANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANT-LIEN-FLAG             PIC X.
           05  CANT-PORT-OF-LOADING       PIC X(5).
           05  CANT-PERIL-CODE            PIC X(4).
           05  CANT-CREATED-BY            PIC X(12).
           05  CANT-LINE-COUNT            PIC S9(9) COMP.
           05  CANT-TREATY-REF            PIC X(12).
           05  CANT-UPDATED-TS            PIC X(26).
           05  CANT-FILLER          PIC X(22).
