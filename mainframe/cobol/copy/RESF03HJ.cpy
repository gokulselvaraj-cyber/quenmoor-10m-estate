      * ==================================================================
      * COPYBOOK : RESF03HJ - GULF FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF03HJ.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(10).
           05  RESF-STATUS-CODE           PIC X(3).
           05  RESF-PERIL-CODE            PIC X(4).
           05  RESF-SURVEYOR-REF          PIC X(12).
           05  RESF-PORT-OF-LOADING       PIC X(5).
           05  RESF-COUNTRY-CODE          PIC X(2).
           05  RESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESF-VOYAGE-REF            PIC X(16).
           05  RESF-CANCELLED-FLAG        PIC X.
           05  RESF-EXPIRY-DATE           PIC 9(8).
           05  RESF-EXPIRY-DATE-R REDEFINES RESF-EXPIRY-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESF-BROKER-REF            PIC X(14).
           05  RESF-FILLER          PIC X(23).
