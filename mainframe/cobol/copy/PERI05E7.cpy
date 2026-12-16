      * ==================================================================
      * COPYBOOK : PERI05E7 - EMEA1INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI05E7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(12).
           05  PERI-EXPIRY-DATE           PIC 9(8).
           05  PERI-EXPIRY-DATE-R REDEFINES PERI-EXPIRY-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-COUNTRY-CODE          PIC X(2).
           05  PERI-QUANTITY              PIC S9(9) COMP.
           05  PERI-PRIORITY              PIC S9(9) COMP.
           05  PERI-LINE-COUNT            PIC S9(9) COMP.
           05  PERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERI-LIEN-FLAG             PIC X.
           05  PERI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERI-UPDATED-TS            PIC X(26).
           05  PERI-PORT-OF-DISCHARGE     PIC X(5).
           05  PERI-TREATY-REF            PIC X(12).
           05  PERI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERI-FILLER          PIC X(23).
