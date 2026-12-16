      * ==================================================================
      * COPYBOOK : DOCO0130 - EMEA OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO0130.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(10).
           05  DOCO-VOYAGE-REF            PIC X(16).
           05  DOCO-BROKER-REF            PIC X(14).
           05  DOCO-REMARKS               PIC X(120).
           05  DOCO-STATUS-CODE           PIC X(3).
           05  DOCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCO-EXPIRY-DATE           PIC 9(8).
           05  DOCO-EXPIRY-DATE-R REDEFINES DOCO-EXPIRY-DATE.
               10  DOCO-YYYY  PIC 9(4).
               10  DOCO-MM    PIC 99.
               10  DOCO-DD    PIC 99.
           05  DOCO-CONTACT-EMAIL         PIC X(80).
           05  DOCO-INSURED-NAME          PIC X(60).
           05  DOCO-PORT-OF-LOADING       PIC X(5).
           05  DOCO-COUNTRY-CODE          PIC X(2).
           05  DOCO-FILLER          PIC X(28).
