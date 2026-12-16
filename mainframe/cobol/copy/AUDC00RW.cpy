      * ==================================================================
      * COPYBOOK : AUDC00RW - EMEA CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC00RW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(16).
           05  AUDC-PRIORITY              PIC S9(9) COMP.
           05  AUDC-UPDATED-TS            PIC X(26).
           05  AUDC-SURVEYOR-REF          PIC X(12).
           05  AUDC-LIEN-FLAG             PIC X.
           05  AUDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDC-APPROVED-FLAG         PIC X.
           05  AUDC-QUANTITY              PIC S9(9) COMP.
           05  AUDC-FILLER          PIC X(36).
