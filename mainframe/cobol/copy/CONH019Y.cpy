      * ==================================================================
      * COPYBOOK : CONH019Y - APAC HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH019Y.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONH-UPDATED-TS            PIC X(26).
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-EXPIRY-DATE           PIC 9(8).
           05  CONH-EXPIRY-DATE-R REDEFINES CONH-EXPIRY-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-PERIL-CODE            PIC X(4).
           05  CONH-FILLER          PIC X(38).
