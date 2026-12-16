      * ==================================================================
      * COPYBOOK : CERP01EN - APAC PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP01EN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-APPROVED-FLAG         PIC X.
           05  CERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERP-EFFECTIVE-DATE        PIC 9(8).
           05  CERP-EFFECTIVE-DATE-R REDEFINES CERP-EFFECTIVE-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-LIEN-FLAG             PIC X.
           05  CERP-REMARKS               PIC X(120).
           05  CERP-INSURED-NAME          PIC X(60).
           05  CERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERP-CANCELLED-FLAG        PIC X.
           05  CERP-FILLER          PIC X(39).
