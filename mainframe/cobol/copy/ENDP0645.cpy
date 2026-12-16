      * ==================================================================
      * COPYBOOK : ENDP0645 - AMER1PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP0645.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(16).
           05  ENDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDP-LINE-COUNT            PIC S9(9) COMP.
           05  ENDP-PERIL-CODE            PIC X(4).
           05  ENDP-APPROVED-FLAG         PIC X.
           05  ENDP-VOYAGE-REF            PIC X(16).
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-SURVEYOR-REF          PIC X(12).
           05  ENDP-FILLER          PIC X(21).
