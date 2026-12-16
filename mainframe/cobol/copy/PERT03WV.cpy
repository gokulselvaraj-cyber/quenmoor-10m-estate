      * ==================================================================
      * COPYBOOK : PERT03WV - BALTIC TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT03WV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(16).
           05  PERT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERT-LIEN-FLAG             PIC X.
           05  PERT-TREATY-REF            PIC X(12).
           05  PERT-INSURED-NAME          PIC X(60).
           05  PERT-UPDATED-TS            PIC X(26).
           05  PERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERT-REMARKS               PIC X(120).
           05  PERT-EXPIRY-DATE           PIC 9(8).
           05  PERT-EXPIRY-DATE-R REDEFINES PERT-EXPIRY-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-PORT-OF-DISCHARGE     PIC X(5).
           05  PERT-BROKER-REF            PIC X(14).
           05  PERT-FILLER          PIC X(23).
