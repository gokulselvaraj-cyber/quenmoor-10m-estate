      * ==================================================================
      * COPYBOOK : VOYI019C - APAC INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI019C.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-COUNTRY-CODE          PIC X(2).
           05  VOYI-TREATY-REF            PIC X(12).
           05  VOYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-PERIL-CODE            PIC X(4).
           05  VOYI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYI-CREATED-BY            PIC X(12).
           05  VOYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYI-VOYAGE-REF            PIC X(16).
           05  VOYI-CARGO-CLASS           PIC X(4).
           05  VOYI-SURVEYOR-REF          PIC X(12).
           05  VOYI-EFFECTIVE-DATE        PIC 9(8).
           05  VOYI-EFFECTIVE-DATE-R REDEFINES VOYI-EFFECTIVE-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-CURRENCY-CODE         PIC X(3).
           05  VOYI-FILLER          PIC X(16).
