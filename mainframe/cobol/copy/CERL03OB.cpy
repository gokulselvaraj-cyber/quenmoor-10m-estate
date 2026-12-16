      * ==================================================================
      * COPYBOOK : CERL03OB - GULF LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL03OB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(16).
           05  CERL-SURVEYOR-REF          PIC X(12).
           05  CERL-CONTACT-EMAIL         PIC X(80).
           05  CERL-STATUS-CODE           PIC X(3).
           05  CERL-PRIORITY              PIC S9(9) COMP.
           05  CERL-CREATED-BY            PIC X(12).
           05  CERL-CANCELLED-FLAG        PIC X.
           05  CERL-CREATED-TS            PIC X(26).
           05  CERL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERL-FILLER          PIC X(27).
