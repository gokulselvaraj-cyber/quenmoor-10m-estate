      * ==================================================================
      * COPYBOOK : RENP00L5 - EMEA PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP00L5.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(10).
           05  RENP-STATUS-CODE           PIC X(3).
           05  RENP-PRIORITY              PIC S9(9) COMP.
           05  RENP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENP-EXPIRY-DATE           PIC 9(8).
           05  RENP-EXPIRY-DATE-R REDEFINES RENP-EXPIRY-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENP-TREATY-REF            PIC X(12).
           05  RENP-LIEN-FLAG             PIC X.
           05  RENP-APPROVED-FLAG         PIC X.
           05  RENP-CREATED-TS            PIC X(26).
           05  RENP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENP-FILLER          PIC X(33).
