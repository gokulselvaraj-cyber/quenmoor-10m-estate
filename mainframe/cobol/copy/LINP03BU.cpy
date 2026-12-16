      * ==================================================================
      * COPYBOOK : LINP03BU - IBERIA PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP03BU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(12).
           05  LINP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINP-STATUS-CODE           PIC X(3).
           05  LINP-REMARKS               PIC X(120).
           05  LINP-CANCELLED-FLAG        PIC X.
           05  LINP-APPROVED-FLAG         PIC X.
           05  LINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINP-PERIL-CODE            PIC X(4).
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-EXPIRY-DATE           PIC 9(8).
           05  LINP-EXPIRY-DATE-R REDEFINES LINP-EXPIRY-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-FILLER          PIC X(34).
