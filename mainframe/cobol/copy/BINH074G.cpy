      * ==================================================================
      * COPYBOOK : BINH074G - NORDIC1HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH074G.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(10).
           05  BINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-LIEN-FLAG             PIC X.
           05  BINH-PORT-OF-DISCHARGE     PIC X(5).
           05  BINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINH-PORT-OF-LOADING       PIC X(5).
           05  BINH-LINE-COUNT            PIC S9(9) COMP.
           05  BINH-FILLER          PIC X(32).
