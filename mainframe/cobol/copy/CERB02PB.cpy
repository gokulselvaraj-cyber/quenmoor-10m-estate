      * ==================================================================
      * COPYBOOK : CERB02PB - NORDIC BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB02PB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(12).
           05  CERB-LIEN-FLAG             PIC X.
           05  CERB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERB-EXPIRY-DATE           PIC 9(8).
           05  CERB-EXPIRY-DATE-R REDEFINES CERB-EXPIRY-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-UPDATED-TS            PIC X(26).
           05  CERB-PORT-OF-LOADING       PIC X(5).
           05  CERB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERB-FILLER          PIC X(39).
