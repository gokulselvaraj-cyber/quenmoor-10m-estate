      * ==================================================================
      * COPYBOOK : CERC052B - EMEA1CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC052B.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(16).
           05  CERC-INSURED-NAME          PIC X(60).
           05  CERC-UPDATED-TS            PIC X(26).
           05  CERC-REMARKS               PIC X(120).
           05  CERC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERC-CURRENCY-CODE         PIC X(3).
           05  CERC-LIEN-FLAG             PIC X.
           05  CERC-APPROVED-FLAG         PIC X.
           05  CERC-STATUS-CODE           PIC X(3).
           05  CERC-FILLER          PIC X(27).
