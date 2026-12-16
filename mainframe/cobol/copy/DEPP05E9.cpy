      * ==================================================================
      * COPYBOOK : DEPP05E9 - EMEA1PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP05E9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-BROKER-REF            PIC X(14).
           05  DEPP-CURRENCY-CODE         PIC X(3).
           05  DEPP-QUANTITY              PIC S9(9) COMP.
           05  DEPP-EXPIRY-DATE           PIC 9(8).
           05  DEPP-EXPIRY-DATE-R REDEFINES DEPP-EXPIRY-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-APPROVED-FLAG         PIC X.
           05  DEPP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPP-CREATED-BY            PIC X(12).
           05  DEPP-PRIORITY              PIC S9(9) COMP.
           05  DEPP-FILLER          PIC X(25).
