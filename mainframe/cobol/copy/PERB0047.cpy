      * ==================================================================
      * COPYBOOK : PERB0047 - BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB0047.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(16).
           05  PERB-EXPIRY-DATE           PIC 9(8).
           05  PERB-EXPIRY-DATE-R REDEFINES PERB-EXPIRY-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-PORT-OF-DISCHARGE     PIC X(5).
           05  PERB-APPROVED-FLAG         PIC X.
           05  PERB-CONTACT-EMAIL         PIC X(80).
           05  PERB-VOYAGE-REF            PIC X(16).
           05  PERB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERB-COUNTRY-CODE          PIC X(2).
           05  PERB-PERIL-CODE            PIC X(4).
           05  PERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERB-QUANTITY              PIC S9(9) COMP.
           05  PERB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERB-INSURED-NAME          PIC X(60).
           05  PERB-FILLER          PIC X(23).
