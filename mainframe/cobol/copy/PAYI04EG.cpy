      * ==================================================================
      * COPYBOOK : PAYI04EG - BALTIC INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI04EG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(16).
           05  PAYI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYI-COUNTRY-CODE          PIC X(2).
           05  PAYI-EXPIRY-DATE           PIC 9(8).
           05  PAYI-EXPIRY-DATE-R REDEFINES PAYI-EXPIRY-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-STATUS-CODE           PIC X(3).
           05  PAYI-CONTACT-EMAIL         PIC X(80).
           05  PAYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYI-VOYAGE-REF            PIC X(16).
           05  PAYI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYI-UPDATED-TS            PIC X(26).
           05  PAYI-FILLER          PIC X(32).
