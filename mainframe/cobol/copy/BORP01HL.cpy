      * ==================================================================
      * COPYBOOK : BORP01HL - APAC PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP01HL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(12).
           05  BORP-LIEN-FLAG             PIC X.
           05  BORP-EXPIRY-DATE           PIC 9(8).
           05  BORP-EXPIRY-DATE-R REDEFINES BORP-EXPIRY-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-COUNTRY-CODE          PIC X(2).
           05  BORP-CREATED-TS            PIC X(26).
           05  BORP-PRIORITY              PIC S9(9) COMP.
           05  BORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-PORT-OF-DISCHARGE     PIC X(5).
           05  BORP-CANCELLED-FLAG        PIC X.
           05  BORP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORP-PERIL-CODE            PIC X(4).
           05  BORP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-FILLER          PIC X(25).
