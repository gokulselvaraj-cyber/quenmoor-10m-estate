      * ==================================================================
      * COPYBOOK : JOUI02AE - NORDIC INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI02AE.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(10).
           05  JOUI-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUI-CARGO-CLASS           PIC X(4).
           05  JOUI-COUNTRY-CODE          PIC X(2).
           05  JOUI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUI-LIEN-FLAG             PIC X.
           05  JOUI-PRIORITY              PIC S9(9) COMP.
           05  JOUI-CURRENCY-CODE         PIC X(3).
           05  JOUI-LINE-COUNT            PIC S9(9) COMP.
           05  JOUI-EXPIRY-DATE           PIC 9(8).
           05  JOUI-EXPIRY-DATE-R REDEFINES JOUI-EXPIRY-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-FILLER          PIC X(30).
