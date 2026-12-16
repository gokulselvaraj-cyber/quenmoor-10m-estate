      * ==================================================================
      * COPYBOOK : DEDI049J - BALTIC INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI049J.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(12).
           05  DEDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDI-LINE-COUNT            PIC S9(9) COMP.
           05  DEDI-PERIL-CODE            PIC X(4).
           05  DEDI-PRIORITY              PIC S9(9) COMP.
           05  DEDI-EXPIRY-DATE           PIC 9(8).
           05  DEDI-EXPIRY-DATE-R REDEFINES DEDI-EXPIRY-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDI-STATUS-CODE           PIC X(3).
           05  DEDI-QUANTITY              PIC S9(9) COMP.
           05  DEDI-FILLER          PIC X(23).
