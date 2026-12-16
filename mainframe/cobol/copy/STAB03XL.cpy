      * ==================================================================
      * COPYBOOK : STAB03XL - BALTIC BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB03XL.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(16).
           05  STAB-REMARKS               PIC X(120).
           05  STAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-PORT-OF-LOADING       PIC X(5).
           05  STAB-SETTLEMENT-DATE       PIC 9(8).
           05  STAB-SETTLEMENT-DATE-R REDEFINES STAB-SETTLEMENT-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-CURRENCY-CODE         PIC X(3).
           05  STAB-PERIL-CODE            PIC X(4).
           05  STAB-STATUS-CODE           PIC X(3).
           05  STAB-LINE-COUNT            PIC S9(9) COMP.
           05  STAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAB-FILLER          PIC X(25).
