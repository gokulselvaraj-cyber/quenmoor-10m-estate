      * ==================================================================
      * COPYBOOK : CERL00WB - EMEA LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL00WB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(16).
           05  CERL-APPROVED-FLAG         PIC X.
           05  CERL-STATUS-CODE           PIC X(3).
           05  CERL-PORT-OF-LOADING       PIC X(5).
           05  CERL-CURRENCY-CODE         PIC X(3).
           05  CERL-EXPIRY-DATE           PIC 9(8).
           05  CERL-EXPIRY-DATE-R REDEFINES CERL-EXPIRY-DATE.
               10  CERL-YYYY  PIC 9(4).
               10  CERL-MM    PIC 99.
               10  CERL-DD    PIC 99.
           05  CERL-CONTACT-EMAIL         PIC X(80).
           05  CERL-LINE-COUNT            PIC S9(9) COMP.
           05  CERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERL-CREATED-TS            PIC X(26).
           05  CERL-INSURED-NAME          PIC X(60).
           05  CERL-FILLER          PIC X(27).
