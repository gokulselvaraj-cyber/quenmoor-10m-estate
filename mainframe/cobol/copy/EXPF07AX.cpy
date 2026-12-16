      * ==================================================================
      * COPYBOOK : EXPF07AX - IBERIA1FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF07AX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(16).
           05  EXPF-LINE-COUNT            PIC S9(9) COMP.
           05  EXPF-SURVEYOR-REF          PIC X(12).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-QUANTITY              PIC S9(9) COMP.
           05  EXPF-VESSEL-NAME           PIC X(40).
           05  EXPF-COUNTRY-CODE          PIC X(2).
           05  EXPF-BROKER-REF            PIC X(14).
           05  EXPF-UPDATED-TS            PIC X(26).
           05  EXPF-FILLER          PIC X(25).
