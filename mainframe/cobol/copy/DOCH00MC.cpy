      * ==================================================================
      * COPYBOOK : DOCH00MC - EMEA HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH00MC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(16).
           05  DOCH-BROKER-REF            PIC X(14).
           05  DOCH-VOYAGE-REF            PIC X(16).
           05  DOCH-REMARKS               PIC X(120).
           05  DOCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCH-EFFECTIVE-DATE        PIC 9(8).
           05  DOCH-EFFECTIVE-DATE-R REDEFINES DOCH-EFFECTIVE-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCH-PRIORITY              PIC S9(9) COMP.
           05  DOCH-CREATED-TS            PIC X(26).
           05  DOCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCH-QUANTITY              PIC S9(9) COMP.
           05  DOCH-FILLER          PIC X(28).
