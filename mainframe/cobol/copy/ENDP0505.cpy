      * ==================================================================
      * COPYBOOK : ENDP0505 - EMEA1PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP0505.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(12).
           05  ENDP-CARGO-CLASS           PIC X(4).
           05  ENDP-QUANTITY              PIC S9(9) COMP.
           05  ENDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDP-LIEN-FLAG             PIC X.
           05  ENDP-SURVEYOR-REF          PIC X(12).
           05  ENDP-VESSEL-NAME           PIC X(40).
           05  ENDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDP-CREATED-TS            PIC X(26).
           05  ENDP-FILLER          PIC X(21).
