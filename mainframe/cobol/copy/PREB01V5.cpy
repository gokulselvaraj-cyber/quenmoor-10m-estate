      * ==================================================================
      * COPYBOOK : PREB01V5 - AMER BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB01V5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(10).
           05  PREB-PRIORITY              PIC S9(9) COMP.
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-CREATED-BY            PIC X(12).
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREB-CURRENCY-CODE         PIC X(3).
           05  PREB-APPROVED-FLAG         PIC X.
           05  PREB-EXPIRY-DATE           PIC 9(8).
           05  PREB-EXPIRY-DATE-R REDEFINES PREB-EXPIRY-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-LIEN-FLAG             PIC X.
           05  PREB-STATUS-CODE           PIC X(3).
           05  PREB-FILLER          PIC X(33).
