      * ==================================================================
      * COPYBOOK : LIMS02WQ - IBERIA STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS02WQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(12).
           05  LIMS-APPROVED-FLAG         PIC X.
           05  LIMS-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMS-EXPIRY-DATE           PIC 9(8).
           05  LIMS-EXPIRY-DATE-R REDEFINES LIMS-EXPIRY-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-CREATED-TS            PIC X(26).
           05  LIMS-UPDATED-TS            PIC X(26).
           05  LIMS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMS-CANCELLED-FLAG        PIC X.
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-FILLER          PIC X(18).
