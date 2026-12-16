      * ==================================================================
      * COPYBOOK : PERI04A7 - BALTIC INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI04A7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(12).
           05  PERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERI-STATUS-CODE           PIC X(3).
           05  PERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERI-VOYAGE-REF            PIC X(16).
           05  PERI-INSURED-NAME          PIC X(60).
           05  PERI-EFFECTIVE-DATE        PIC 9(8).
           05  PERI-EFFECTIVE-DATE-R REDEFINES PERI-EFFECTIVE-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-CARGO-CLASS           PIC X(4).
           05  PERI-COUNTRY-CODE          PIC X(2).
           05  PERI-FILLER          PIC X(23).
