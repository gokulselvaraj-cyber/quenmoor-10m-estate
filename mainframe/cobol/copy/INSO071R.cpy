      * ==================================================================
      * COPYBOOK : INSO071R - NORDIC1OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO071R.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSO-PRIORITY              PIC S9(9) COMP.
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-LINE-COUNT            PIC S9(9) COMP.
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-FILLER          PIC X(31).
