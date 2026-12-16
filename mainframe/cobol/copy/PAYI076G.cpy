      * ==================================================================
      * COPYBOOK : PAYI076G - NORDIC1INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI076G.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(12).
           05  PAYI-CREATED-BY            PIC X(12).
           05  PAYI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYI-SURVEYOR-REF          PIC X(12).
           05  PAYI-INSURED-NAME          PIC X(60).
           05  PAYI-STATUS-CODE           PIC X(3).
           05  PAYI-CONTACT-EMAIL         PIC X(80).
           05  PAYI-PRIORITY              PIC S9(9) COMP.
           05  PAYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYI-PERIL-CODE            PIC X(4).
           05  PAYI-EFFECTIVE-DATE        PIC 9(8).
           05  PAYI-EFFECTIVE-DATE-R REDEFINES PAYI-EFFECTIVE-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-FILLER          PIC X(32).
