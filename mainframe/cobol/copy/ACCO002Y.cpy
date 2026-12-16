      * ==================================================================
      * COPYBOOK : ACCO002Y - OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO002Y.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(12).
           05  ACCO-CARGO-CLASS           PIC X(4).
           05  ACCO-SURVEYOR-REF          PIC X(12).
           05  ACCO-LIEN-FLAG             PIC X.
           05  ACCO-INSURED-NAME          PIC X(60).
           05  ACCO-STATUS-CODE           PIC X(3).
           05  ACCO-BROKER-REF            PIC X(14).
           05  ACCO-CURRENCY-CODE         PIC X(3).
           05  ACCO-FILLER          PIC X(26).
