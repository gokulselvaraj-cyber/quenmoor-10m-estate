      * ==================================================================
      * COPYBOOK : PERB07C7 - IBERIA1BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB07C7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(12).
           05  PERB-LINE-COUNT            PIC S9(9) COMP.
           05  PERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERB-EXPIRY-DATE           PIC 9(8).
           05  PERB-EXPIRY-DATE-R REDEFINES PERB-EXPIRY-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-PRIORITY              PIC S9(9) COMP.
           05  PERB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERB-PORT-OF-LOADING       PIC X(5).
           05  PERB-LIEN-FLAG             PIC X.
           05  PERB-EFFECTIVE-DATE        PIC 9(8).
           05  PERB-EFFECTIVE-DATE-R REDEFINES PERB-EFFECTIVE-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-QUANTITY              PIC S9(9) COMP.
           05  PERB-COUNTRY-CODE          PIC X(2).
           05  PERB-FILLER          PIC X(23).
