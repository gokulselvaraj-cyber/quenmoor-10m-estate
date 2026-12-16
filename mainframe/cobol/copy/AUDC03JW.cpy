      * ==================================================================
      * COPYBOOK : AUDC03JW - GULF CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC03JW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(12).
           05  AUDC-VOYAGE-REF            PIC X(16).
           05  AUDC-CANCELLED-FLAG        PIC X.
           05  AUDC-QUANTITY              PIC S9(9) COMP.
           05  AUDC-STATUS-CODE           PIC X(3).
           05  AUDC-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDC-VESSEL-NAME           PIC X(40).
           05  AUDC-TREATY-REF            PIC X(12).
           05  AUDC-SURVEYOR-REF          PIC X(12).
           05  AUDC-FILLER          PIC X(36).
