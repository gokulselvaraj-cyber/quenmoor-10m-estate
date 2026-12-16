      * ==================================================================
      * COPYBOOK : TRES04TK - LEVANT STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES04TK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(10).
           05  TRES-SURVEYOR-REF          PIC X(12).
           05  TRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRES-INSURED-NAME          PIC X(60).
           05  TRES-CREATED-TS            PIC X(26).
           05  TRES-CARGO-CLASS           PIC X(4).
           05  TRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRES-LIEN-FLAG             PIC X.
           05  TRES-REMARKS               PIC X(120).
           05  TRES-PRIORITY              PIC S9(9) COMP.
           05  TRES-CANCELLED-FLAG        PIC X.
           05  TRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TRES-FILLER          PIC X(24).
