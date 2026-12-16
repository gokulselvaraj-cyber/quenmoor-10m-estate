      * ==================================================================
      * COPYBOOK : INSL02WG - IBERIA LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL02WG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-FILLER          PIC X(32).
