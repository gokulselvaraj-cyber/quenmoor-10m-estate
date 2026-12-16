      * ==================================================================
      * COPYBOOK : CLAI01JU - APAC INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI01JU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-VOYAGE-REF            PIC X(16).
           05  CLAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-PORT-OF-LOADING       PIC X(5).
           05  CLAI-EFFECTIVE-DATE        PIC 9(8).
           05  CLAI-EFFECTIVE-DATE-R REDEFINES CLAI-EFFECTIVE-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-QUANTITY              PIC S9(9) COMP.
           05  CLAI-CARGO-CLASS           PIC X(4).
           05  CLAI-FILLER          PIC X(34).
