      * ==================================================================
      * COPYBOOK : INSL041F - BALTIC LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL041F.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-PERIL-CODE            PIC X(4).
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-CONTACT-EMAIL         PIC X(80).
           05  INSL-FILLER          PIC X(19).
