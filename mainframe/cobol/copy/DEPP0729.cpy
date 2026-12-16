      * ==================================================================
      * COPYBOOK : DEPP0729 - NORDIC1PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP0729.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(16).
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-LINE-COUNT            PIC S9(9) COMP.
           05  DEPP-CANCELLED-FLAG        PIC X.
           05  DEPP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPP-COUNTRY-CODE          PIC X(2).
           05  DEPP-VOYAGE-REF            PIC X(16).
           05  DEPP-STATUS-CODE           PIC X(3).
           05  DEPP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPP-SETTLEMENT-DATE       PIC 9(8).
           05  DEPP-SETTLEMENT-DATE-R REDEFINES DEPP-SETTLEMENT-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-CURRENCY-CODE         PIC X(3).
           05  DEPP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPP-FILLER          PIC X(25).
