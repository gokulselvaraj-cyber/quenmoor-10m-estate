      * ==================================================================
      * COPYBOOK : CANI04W6 - LEVANT INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI04W6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(10).
           05  CANI-SETTLEMENT-DATE       PIC 9(8).
           05  CANI-SETTLEMENT-DATE-R REDEFINES CANI-SETTLEMENT-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-LIEN-FLAG             PIC X.
           05  CANI-APPROVED-FLAG         PIC X.
           05  CANI-CREATED-TS            PIC X(26).
           05  CANI-CURRENCY-CODE         PIC X(3).
           05  CANI-EFFECTIVE-DATE        PIC 9(8).
           05  CANI-EFFECTIVE-DATE-R REDEFINES CANI-EFFECTIVE-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-TREATY-REF            PIC X(12).
           05  CANI-PRIORITY              PIC S9(9) COMP.
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-FILLER          PIC X(22).
