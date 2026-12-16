      * ==================================================================
      * COPYBOOK : POLR021C - AMER REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR021C.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-PERIL-CODE            PIC X(4).
           05  POLR-UPDATED-TS            PIC X(26).
           05  POLR-APPROVED-FLAG         PIC X.
           05  POLR-CREATED-BY            PIC X(12).
           05  POLR-STATUS-CODE           PIC X(3).
           05  POLR-TREATY-REF            PIC X(12).
           05  POLR-VESSEL-NAME           PIC X(40).
           05  POLR-LINE-COUNT            PIC S9(9) COMP.
           05  POLR-CARGO-CLASS           PIC X(4).
           05  POLR-FILLER          PIC X(16).
