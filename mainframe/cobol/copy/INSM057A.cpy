      * ==================================================================
      * COPYBOOK : INSM057A - EMEA1MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM057A.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-INSURED-NAME          PIC X(60).
           05  INSM-STATUS-CODE           PIC X(3).
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-FILLER          PIC X(38).
