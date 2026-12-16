      * ==================================================================
      * COPYBOOK : INSL05PF - APAC1LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL05PF.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-EXPIRY-DATE           PIC 9(8).
           05  INSL-EXPIRY-DATE-R REDEFINES INSL-EXPIRY-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-PERIL-CODE            PIC X(4).
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-FILLER          PIC X(19).
