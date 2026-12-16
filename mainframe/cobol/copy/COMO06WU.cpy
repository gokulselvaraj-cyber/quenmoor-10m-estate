      * ==================================================================
      * COPYBOOK : COMO06WU - NORDIC1OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO06WU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(12).
           05  COMO-VESSEL-NAME           PIC X(40).
           05  COMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMO-APPROVED-FLAG         PIC X.
           05  COMO-CREATED-BY            PIC X(12).
           05  COMO-VOYAGE-REF            PIC X(16).
           05  COMO-EXPIRY-DATE           PIC 9(8).
           05  COMO-EXPIRY-DATE-R REDEFINES COMO-EXPIRY-DATE.
               10  COMO-YYYY  PIC 9(4).
               10  COMO-MM    PIC 99.
               10  COMO-DD    PIC 99.
           05  COMO-PRIORITY              PIC S9(9) COMP.
           05  COMO-LIEN-FLAG             PIC X.
           05  COMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMO-QUANTITY              PIC S9(9) COMP.
           05  COMO-FILLER          PIC X(22).
