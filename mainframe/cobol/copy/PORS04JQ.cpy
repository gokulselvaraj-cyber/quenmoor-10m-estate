      * ==================================================================
      * COPYBOOK : PORS04JQ - LEVANT STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS04JQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(16).
           05  PORS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORS-CARGO-CLASS           PIC X(4).
           05  PORS-PERIL-CODE            PIC X(4).
           05  PORS-TREATY-REF            PIC X(12).
           05  PORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORS-SETTLEMENT-DATE       PIC 9(8).
           05  PORS-SETTLEMENT-DATE-R REDEFINES PORS-SETTLEMENT-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-APPROVED-FLAG         PIC X.
           05  PORS-VOYAGE-REF            PIC X(16).
           05  PORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORS-FILLER          PIC X(30).
