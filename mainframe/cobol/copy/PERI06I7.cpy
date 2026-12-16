      * ==================================================================
      * COPYBOOK : PERI06I7 - AMER1INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI06I7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(10).
           05  PERI-VOYAGE-REF            PIC X(16).
           05  PERI-REMARKS               PIC X(120).
           05  PERI-CREATED-TS            PIC X(26).
           05  PERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERI-TREATY-REF            PIC X(12).
           05  PERI-COUNTRY-CODE          PIC X(2).
           05  PERI-CANCELLED-FLAG        PIC X.
           05  PERI-FILLER          PIC X(23).
