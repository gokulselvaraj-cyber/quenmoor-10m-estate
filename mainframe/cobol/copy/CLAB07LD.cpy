      * ==================================================================
      * COPYBOOK : CLAB07LD - IBERIA1BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB07LD.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(12).
           05  CLAB-SURVEYOR-REF          PIC X(12).
           05  CLAB-APPROVED-FLAG         PIC X.
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-PRIORITY              PIC S9(9) COMP.
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-CREATED-TS            PIC X(26).
           05  CLAB-STATUS-CODE           PIC X(3).
           05  CLAB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-FILLER          PIC X(17).
