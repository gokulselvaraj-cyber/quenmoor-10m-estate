      * ==================================================================
      * COPYBOOK : EXPF04IX - LEVANT FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF04IX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(12).
           05  EXPF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPF-SURVEYOR-REF          PIC X(12).
           05  EXPF-QUANTITY              PIC S9(9) COMP.
           05  EXPF-COUNTRY-CODE          PIC X(2).
           05  EXPF-CREATED-TS            PIC X(26).
           05  EXPF-TREATY-REF            PIC X(12).
           05  EXPF-CREATED-BY            PIC X(12).
           05  EXPF-CURRENCY-CODE         PIC X(3).
           05  EXPF-FILLER          PIC X(25).
