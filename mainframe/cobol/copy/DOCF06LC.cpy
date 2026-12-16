      * ==================================================================
      * COPYBOOK : DOCF06LC - AMER1FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF06LC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(12).
           05  DOCF-BROKER-REF            PIC X(14).
           05  DOCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCF-LINE-COUNT            PIC S9(9) COMP.
           05  DOCF-CURRENCY-CODE         PIC X(3).
           05  DOCF-CREATED-BY            PIC X(12).
           05  DOCF-SETTLEMENT-DATE       PIC 9(8).
           05  DOCF-SETTLEMENT-DATE-R REDEFINES DOCF-SETTLEMENT-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCF-VOYAGE-REF            PIC X(16).
           05  DOCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCF-PORT-OF-LOADING       PIC X(5).
           05  DOCF-FILLER          PIC X(16).
