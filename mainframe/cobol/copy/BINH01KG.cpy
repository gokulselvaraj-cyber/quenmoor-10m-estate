      * ==================================================================
      * COPYBOOK : BINH01KG - APAC HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH01KG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(16).
           05  BINH-CREATED-BY            PIC X(12).
           05  BINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINH-PORT-OF-DISCHARGE     PIC X(5).
           05  BINH-CONTACT-EMAIL         PIC X(80).
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-EXPIRY-DATE           PIC 9(8).
           05  BINH-EXPIRY-DATE-R REDEFINES BINH-EXPIRY-DATE.
               10  BINH-YYYY  PIC 9(4).
               10  BINH-MM    PIC 99.
               10  BINH-DD    PIC 99.
           05  BINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINH-SETTLEMENT-DATE       PIC 9(8).
           05  BINH-SETTLEMENT-DATE-R REDEFINES BINH-SETTLEMENT-DATE.
               10  BINH-YYYY  PIC 9(4).
               10  BINH-MM    PIC 99.
               10  BINH-DD    PIC 99.
           05  BINH-FILLER          PIC X(32).
