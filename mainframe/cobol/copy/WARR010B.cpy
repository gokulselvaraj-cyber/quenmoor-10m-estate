      * ==================================================================
      * COPYBOOK : WARR010B - EMEA REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR010B.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(16).
           05  WARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-LIEN-FLAG             PIC X.
           05  WARR-CARGO-CLASS           PIC X(4).
           05  WARR-EFFECTIVE-DATE        PIC 9(8).
           05  WARR-EFFECTIVE-DATE-R REDEFINES WARR-EFFECTIVE-DATE.
               10  WARR-YYYY  PIC 9(4).
               10  WARR-MM    PIC 99.
               10  WARR-DD    PIC 99.
           05  WARR-APPROVED-FLAG         PIC X.
           05  WARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARR-VESSEL-NAME           PIC X(40).
           05  WARR-REMARKS               PIC X(120).
           05  WARR-FILLER          PIC X(27).
