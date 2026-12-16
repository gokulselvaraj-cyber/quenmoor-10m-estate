      * ==================================================================
      * COPYBOOK : PAYI05IG - EMEA1INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI05IG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(16).
           05  PAYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYI-QUANTITY              PIC S9(9) COMP.
           05  PAYI-CANCELLED-FLAG        PIC X.
           05  PAYI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYI-EXPIRY-DATE           PIC 9(8).
           05  PAYI-EXPIRY-DATE-R REDEFINES PAYI-EXPIRY-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-COUNTRY-CODE          PIC X(2).
           05  PAYI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYI-VOYAGE-REF            PIC X(16).
           05  PAYI-LIEN-FLAG             PIC X.
           05  PAYI-VESSEL-NAME           PIC X(40).
           05  PAYI-SURVEYOR-REF          PIC X(12).
           05  PAYI-FILLER          PIC X(32).
