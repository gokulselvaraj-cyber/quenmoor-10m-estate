      * ==================================================================
      * COPYBOOK : POLR035C - IBERIA REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR035C.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-LIEN-FLAG             PIC X.
           05  POLR-REMARKS               PIC X(120).
           05  POLR-CARGO-CLASS           PIC X(4).
           05  POLR-STATUS-CODE           PIC X(3).
           05  POLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLR-EXPIRY-DATE           PIC 9(8).
           05  POLR-EXPIRY-DATE-R REDEFINES POLR-EXPIRY-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-VOYAGE-REF            PIC X(16).
           05  POLR-FILLER          PIC X(16).
