      * ==================================================================
      * COPYBOOK : INSI08BG - GULF1INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI08BG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-REMARKS               PIC X(120).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-SETTLEMENT-DATE       PIC 9(8).
           05  INSI-SETTLEMENT-DATE-R REDEFINES INSI-SETTLEMENT-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-FILLER          PIC X(20).
