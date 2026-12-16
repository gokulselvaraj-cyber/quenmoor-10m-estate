      * ==================================================================
      * COPYBOOK : ENDP02S5 - IBERIA PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP02S5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(10).
           05  ENDP-UPDATED-TS            PIC X(26).
           05  ENDP-CURRENCY-CODE         PIC X(3).
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-CONTACT-EMAIL         PIC X(80).
           05  ENDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDP-SURVEYOR-REF          PIC X(12).
           05  ENDP-PERIL-CODE            PIC X(4).
           05  ENDP-SETTLEMENT-DATE       PIC 9(8).
           05  ENDP-SETTLEMENT-DATE-R REDEFINES ENDP-SETTLEMENT-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-QUANTITY              PIC S9(9) COMP.
           05  ENDP-STATUS-CODE           PIC X(3).
           05  ENDP-CREATED-BY            PIC X(12).
           05  ENDP-FILLER          PIC X(21).
