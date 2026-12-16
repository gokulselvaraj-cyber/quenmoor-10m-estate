      * ==================================================================
      * COPYBOOK : CONI01AC - APAC INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI01AC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(16).
           05  CONI-VOYAGE-REF            PIC X(16).
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-EXPIRY-DATE           PIC 9(8).
           05  CONI-EXPIRY-DATE-R REDEFINES CONI-EXPIRY-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-PRIORITY              PIC S9(9) COMP.
           05  CONI-PORT-OF-LOADING       PIC X(5).
           05  CONI-PERIL-CODE            PIC X(4).
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-STATUS-CODE           PIC X(3).
           05  CONI-FILLER          PIC X(28).
