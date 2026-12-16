      * ==================================================================
      * COPYBOOK : CONL033C - IBERIA LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL033C.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-STATUS-CODE           PIC X(3).
           05  CONL-LINE-COUNT            PIC S9(9) COMP.
           05  CONL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONL-EXPIRY-DATE           PIC 9(8).
           05  CONL-EXPIRY-DATE-R REDEFINES CONL-EXPIRY-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-VOYAGE-REF            PIC X(16).
           05  CONL-TREATY-REF            PIC X(12).
           05  CONL-PERIL-CODE            PIC X(4).
           05  CONL-PRIORITY              PIC S9(9) COMP.
           05  CONL-QUANTITY              PIC S9(9) COMP.
           05  CONL-SURVEYOR-REF          PIC X(12).
           05  CONL-FILLER          PIC X(16).
