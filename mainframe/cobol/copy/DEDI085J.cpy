      * ==================================================================
      * COPYBOOK : DEDI085J - GULF1INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI085J.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(12).
           05  DEDI-BROKER-REF            PIC X(14).
           05  DEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-UPDATED-TS            PIC X(26).
           05  DEDI-CONTACT-EMAIL         PIC X(80).
           05  DEDI-EXPIRY-DATE           PIC 9(8).
           05  DEDI-EXPIRY-DATE-R REDEFINES DEDI-EXPIRY-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDI-PRIORITY              PIC S9(9) COMP.
           05  DEDI-COUNTRY-CODE          PIC X(2).
           05  DEDI-STATUS-CODE           PIC X(3).
           05  DEDI-LINE-COUNT            PIC S9(9) COMP.
           05  DEDI-FILLER          PIC X(23).
