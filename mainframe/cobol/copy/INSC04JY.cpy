      * ==================================================================
      * COPYBOOK : INSC04JY - LEVANT CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC04JY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-FILLER          PIC X(38).
