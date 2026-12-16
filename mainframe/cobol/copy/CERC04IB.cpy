      * ==================================================================
      * COPYBOOK : CERC04IB - LEVANT CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC04IB.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(10).
           05  CERC-INSURED-NAME          PIC X(60).
           05  CERC-VOYAGE-REF            PIC X(16).
           05  CERC-CANCELLED-FLAG        PIC X.
           05  CERC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERC-VESSEL-NAME           PIC X(40).
           05  CERC-CARGO-CLASS           PIC X(4).
           05  CERC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERC-CREATED-BY            PIC X(12).
           05  CERC-REMARKS               PIC X(120).
           05  CERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERC-FILLER          PIC X(27).
