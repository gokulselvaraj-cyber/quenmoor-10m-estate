      * ==================================================================
      * COPYBOOK : ENDP01O5 - AMER PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP01O5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(16).
           05  ENDP-PRIORITY              PIC S9(9) COMP.
           05  ENDP-TREATY-REF            PIC X(12).
           05  ENDP-CARGO-CLASS           PIC X(4).
           05  ENDP-VESSEL-NAME           PIC X(40).
           05  ENDP-STATUS-CODE           PIC X(3).
           05  ENDP-EXPIRY-DATE           PIC 9(8).
           05  ENDP-EXPIRY-DATE-R REDEFINES ENDP-EXPIRY-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDP-VOYAGE-REF            PIC X(16).
           05  ENDP-CANCELLED-FLAG        PIC X.
           05  ENDP-FILLER          PIC X(21).
