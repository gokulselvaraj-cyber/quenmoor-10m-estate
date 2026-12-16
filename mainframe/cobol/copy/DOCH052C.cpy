      * ==================================================================
      * COPYBOOK : DOCH052C - EMEA1HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH052C.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(16).
           05  DOCH-PRIORITY              PIC S9(9) COMP.
           05  DOCH-CURRENCY-CODE         PIC X(3).
           05  DOCH-SETTLEMENT-DATE       PIC 9(8).
           05  DOCH-SETTLEMENT-DATE-R REDEFINES DOCH-SETTLEMENT-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-LINE-COUNT            PIC S9(9) COMP.
           05  DOCH-STATUS-CODE           PIC X(3).
           05  DOCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCH-FILLER          PIC X(28).
