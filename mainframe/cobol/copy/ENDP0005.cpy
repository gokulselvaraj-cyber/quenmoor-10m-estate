      * ==================================================================
      * COPYBOOK : ENDP0005 - PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP0005.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(10).
           05  ENDP-STATUS-CODE           PIC X(3).
           05  ENDP-UPDATED-TS            PIC X(26).
           05  ENDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDP-LIEN-FLAG             PIC X.
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-CANCELLED-FLAG        PIC X.
           05  ENDP-QUANTITY              PIC S9(9) COMP.
           05  ENDP-CARGO-CLASS           PIC X(4).
           05  ENDP-FILLER          PIC X(21).
