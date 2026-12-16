      * ==================================================================
      * COPYBOOK : LIMS01SQ - AMER STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS01SQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(10).
           05  LIMS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMS-PORT-OF-LOADING       PIC X(5).
           05  LIMS-EXPIRY-DATE           PIC 9(8).
           05  LIMS-EXPIRY-DATE-R REDEFINES LIMS-EXPIRY-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-EFFECTIVE-DATE        PIC 9(8).
           05  LIMS-EFFECTIVE-DATE-R REDEFINES LIMS-EFFECTIVE-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-SETTLEMENT-DATE       PIC 9(8).
           05  LIMS-SETTLEMENT-DATE-R REDEFINES LIMS-SETTLEMENT-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-PERIL-CODE            PIC X(4).
           05  LIMS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMS-CONTACT-EMAIL         PIC X(80).
           05  LIMS-FILLER          PIC X(18).
