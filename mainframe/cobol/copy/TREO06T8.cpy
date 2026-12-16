      * ==================================================================
      * COPYBOOK : TREO06T8 - NORDIC1OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO06T8.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(12).
           05  TREO-PRIORITY              PIC S9(9) COMP.
           05  TREO-LIEN-FLAG             PIC X.
           05  TREO-APPROVED-FLAG         PIC X.
           05  TREO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREO-UPDATED-TS            PIC X(26).
           05  TREO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREO-EFFECTIVE-DATE        PIC 9(8).
           05  TREO-EFFECTIVE-DATE-R REDEFINES TREO-EFFECTIVE-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-PORT-OF-DISCHARGE     PIC X(5).
           05  TREO-CARGO-CLASS           PIC X(4).
           05  TREO-VESSEL-NAME           PIC X(40).
           05  TREO-FILLER          PIC X(36).
