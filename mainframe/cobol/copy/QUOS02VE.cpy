      * ==================================================================
      * COPYBOOK : QUOS02VE - IBERIA STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS02VE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-EXPIRY-DATE           PIC 9(8).
           05  QUOS-EXPIRY-DATE-R REDEFINES QUOS-EXPIRY-DATE.
               10  QUOS-YYYY  PIC 9(4).
               10  QUOS-MM    PIC 99.
               10  QUOS-DD    PIC 99.
           05  QUOS-SURVEYOR-REF          PIC X(12).
           05  QUOS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOS-TREATY-REF            PIC X(12).
           05  QUOS-LIEN-FLAG             PIC X.
           05  QUOS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOS-REMARKS               PIC X(120).
           05  QUOS-CANCELLED-FLAG        PIC X.
           05  QUOS-VESSEL-NAME           PIC X(40).
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-PERIL-CODE            PIC X(4).
           05  QUOS-FILLER          PIC X(18).
