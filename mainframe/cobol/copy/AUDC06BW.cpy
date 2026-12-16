      * ==================================================================
      * COPYBOOK : AUDC06BW - AMER1CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC06BW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(12).
           05  AUDC-SURVEYOR-REF          PIC X(12).
           05  AUDC-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-PORT-OF-LOADING       PIC X(5).
           05  AUDC-APPROVED-FLAG         PIC X.
           05  AUDC-INSURED-NAME          PIC X(60).
           05  AUDC-CREATED-TS            PIC X(26).
           05  AUDC-BROKER-REF            PIC X(14).
           05  AUDC-UPDATED-TS            PIC X(26).
           05  AUDC-CARGO-CLASS           PIC X(4).
           05  AUDC-REMARKS               PIC X(120).
           05  AUDC-STATUS-CODE           PIC X(3).
           05  AUDC-FILLER          PIC X(36).
