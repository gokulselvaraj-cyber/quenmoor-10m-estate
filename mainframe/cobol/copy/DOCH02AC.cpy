      * ==================================================================
      * COPYBOOK : DOCH02AC - NORDIC HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH02AC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(12).
           05  DOCH-LIEN-FLAG             PIC X.
           05  DOCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCH-TREATY-REF            PIC X(12).
           05  DOCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCH-EXPIRY-DATE           PIC 9(8).
           05  DOCH-EXPIRY-DATE-R REDEFINES DOCH-EXPIRY-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-CREATED-TS            PIC X(26).
           05  DOCH-FILLER          PIC X(28).
