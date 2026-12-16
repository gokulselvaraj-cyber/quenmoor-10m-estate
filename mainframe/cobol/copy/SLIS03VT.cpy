      * ==================================================================
      * COPYBOOK : SLIS03VT - GULF STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS03VT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(12).
           05  SLIS-CURRENCY-CODE         PIC X(3).
           05  SLIS-LINE-COUNT            PIC S9(9) COMP.
           05  SLIS-SETTLEMENT-DATE       PIC 9(8).
           05  SLIS-SETTLEMENT-DATE-R REDEFINES SLIS-SETTLEMENT-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-PORT-OF-LOADING       PIC X(5).
           05  SLIS-APPROVED-FLAG         PIC X.
           05  SLIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-INSURED-NAME          PIC X(60).
           05  SLIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIS-TREATY-REF            PIC X(12).
           05  SLIS-CANCELLED-FLAG        PIC X.
           05  SLIS-FILLER          PIC X(33).
