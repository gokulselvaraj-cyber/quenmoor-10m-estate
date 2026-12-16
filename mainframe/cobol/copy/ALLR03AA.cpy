      * ==================================================================
      * COPYBOOK : ALLR03AA - IBERIA REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR03AA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(12).
           05  ALLR-EXPIRY-DATE           PIC 9(8).
           05  ALLR-EXPIRY-DATE-R REDEFINES ALLR-EXPIRY-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-LIEN-FLAG             PIC X.
           05  ALLR-PORT-OF-LOADING       PIC X(5).
           05  ALLR-PRIORITY              PIC S9(9) COMP.
           05  ALLR-APPROVED-FLAG         PIC X.
           05  ALLR-SURVEYOR-REF          PIC X(12).
           05  ALLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLR-TREATY-REF            PIC X(12).
           05  ALLR-REMARKS               PIC X(120).
           05  ALLR-FILLER          PIC X(26).
