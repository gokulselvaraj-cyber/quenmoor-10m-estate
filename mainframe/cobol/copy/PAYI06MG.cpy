      * ==================================================================
      * COPYBOOK : PAYI06MG - AMER1INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI06MG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(16).
           05  PAYI-PORT-OF-LOADING       PIC X(5).
           05  PAYI-SURVEYOR-REF          PIC X(12).
           05  PAYI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYI-CREATED-BY            PIC X(12).
           05  PAYI-SETTLEMENT-DATE       PIC 9(8).
           05  PAYI-SETTLEMENT-DATE-R REDEFINES PAYI-SETTLEMENT-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-CREATED-TS            PIC X(26).
           05  PAYI-STATUS-CODE           PIC X(3).
           05  PAYI-LIEN-FLAG             PIC X.
           05  PAYI-CONTACT-EMAIL         PIC X(80).
           05  PAYI-FILLER          PIC X(32).
