      * ==================================================================
      * COPYBOOK : PERB03G7 - GULF BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB03G7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(10).
           05  PERB-LIEN-FLAG             PIC X.
           05  PERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERB-CREATED-TS            PIC X(26).
           05  PERB-REMARKS               PIC X(120).
           05  PERB-EFFECTIVE-DATE        PIC 9(8).
           05  PERB-EFFECTIVE-DATE-R REDEFINES PERB-EFFECTIVE-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERB-PRIORITY              PIC S9(9) COMP.
           05  PERB-FILLER          PIC X(23).
