      * ==================================================================
      * COPYBOOK : ENDP04G5 - LEVANT PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP04G5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(12).
           05  ENDP-QUANTITY              PIC S9(9) COMP.
           05  ENDP-UPDATED-TS            PIC X(26).
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-EXPIRY-DATE           PIC 9(8).
           05  ENDP-EXPIRY-DATE-R REDEFINES ENDP-EXPIRY-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDP-SURVEYOR-REF          PIC X(12).
           05  ENDP-CREATED-BY            PIC X(12).
           05  ENDP-APPROVED-FLAG         PIC X.
           05  ENDP-CREATED-TS            PIC X(26).
           05  ENDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDP-BROKER-REF            PIC X(14).
           05  ENDP-FILLER          PIC X(21).
