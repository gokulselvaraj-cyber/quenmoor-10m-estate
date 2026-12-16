      * ==================================================================
      * COPYBOOK : QUOS02BE - NORDIC STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS02BE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-CURRENCY-CODE         PIC X(3).
           05  QUOS-EFFECTIVE-DATE        PIC 9(8).
           05  QUOS-EFFECTIVE-DATE-R REDEFINES QUOS-EFFECTIVE-DATE.
               10  QUOS-YYYY  PIC 9(4).
               10  QUOS-MM    PIC 99.
               10  QUOS-DD    PIC 99.
           05  QUOS-VESSEL-NAME           PIC X(40).
           05  QUOS-PORT-OF-LOADING       PIC X(5).
           05  QUOS-APPROVED-FLAG         PIC X.
           05  QUOS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOS-CANCELLED-FLAG        PIC X.
           05  QUOS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-QUANTITY              PIC S9(9) COMP.
           05  QUOS-FILLER          PIC X(18).
