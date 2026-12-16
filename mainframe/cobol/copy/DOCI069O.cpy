      * ==================================================================
      * COPYBOOK : DOCI069O - AMER1INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI069O.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(16).
           05  DOCI-CARGO-CLASS           PIC X(4).
           05  DOCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCI-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCI-PERIL-CODE            PIC X(4).
           05  DOCI-REMARKS               PIC X(120).
           05  DOCI-SETTLEMENT-DATE       PIC 9(8).
           05  DOCI-SETTLEMENT-DATE-R REDEFINES DOCI-SETTLEMENT-DATE.
               10  DOCI-YYYY  PIC 9(4).
               10  DOCI-MM    PIC 99.
               10  DOCI-DD    PIC 99.
           05  DOCI-FILLER          PIC X(28).
