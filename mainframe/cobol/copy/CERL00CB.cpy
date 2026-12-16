      * ==================================================================
      * COPYBOOK : CERL00CB - LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL00CB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(12).
           05  CERL-STATUS-CODE           PIC X(3).
           05  CERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERL-TREATY-REF            PIC X(12).
           05  CERL-BROKER-REF            PIC X(14).
           05  CERL-PRIORITY              PIC S9(9) COMP.
           05  CERL-VESSEL-NAME           PIC X(40).
           05  CERL-EFFECTIVE-DATE        PIC 9(8).
           05  CERL-EFFECTIVE-DATE-R REDEFINES CERL-EFFECTIVE-DATE.
               10  CERL-YYYY  PIC 9(4).
               10  CERL-MM    PIC 99.
               10  CERL-DD    PIC 99.
           05  CERL-CREATED-BY            PIC X(12).
           05  CERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERL-FILLER          PIC X(27).
