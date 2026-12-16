      * ==================================================================
      * COPYBOOK : PORH026Q - AMER HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH026Q.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(10).
           05  PORH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORH-REMARKS               PIC X(120).
           05  PORH-SURVEYOR-REF          PIC X(12).
           05  PORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORH-LIEN-FLAG             PIC X.
           05  PORH-CONTACT-EMAIL         PIC X(80).
           05  PORH-EXPIRY-DATE           PIC 9(8).
           05  PORH-EXPIRY-DATE-R REDEFINES PORH-EXPIRY-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-FILLER          PIC X(18).
