      * ==================================================================
      * COPYBOOK : MANM041B - BALTIC MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM041B.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(16).
           05  MANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANM-VOYAGE-REF            PIC X(16).
           05  MANM-CONTACT-EMAIL         PIC X(80).
           05  MANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANM-CREATED-BY            PIC X(12).
           05  MANM-COUNTRY-CODE          PIC X(2).
           05  MANM-INSURED-NAME          PIC X(60).
           05  MANM-SURVEYOR-REF          PIC X(12).
           05  MANM-CREATED-TS            PIC X(26).
           05  MANM-EFFECTIVE-DATE        PIC 9(8).
           05  MANM-EFFECTIVE-DATE-R REDEFINES MANM-EFFECTIVE-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-APPROVED-FLAG         PIC X.
           05  MANM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANM-FILLER          PIC X(39).
