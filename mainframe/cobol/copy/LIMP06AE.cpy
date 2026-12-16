      * ==================================================================
      * COPYBOOK : LIMP06AE - AMER1PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP06AE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(16).
           05  LIMP-CREATED-BY            PIC X(12).
           05  LIMP-TREATY-REF            PIC X(12).
           05  LIMP-SETTLEMENT-DATE       PIC 9(8).
           05  LIMP-SETTLEMENT-DATE-R REDEFINES LIMP-SETTLEMENT-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMP-LIEN-FLAG             PIC X.
           05  LIMP-APPROVED-FLAG         PIC X.
           05  LIMP-CANCELLED-FLAG        PIC X.
           05  LIMP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMP-LINE-COUNT            PIC S9(9) COMP.
           05  LIMP-PERIL-CODE            PIC X(4).
           05  LIMP-VOYAGE-REF            PIC X(16).
           05  LIMP-FILLER          PIC X(30).
