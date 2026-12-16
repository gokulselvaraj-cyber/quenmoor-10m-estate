      * ==================================================================
      * COPYBOOK : SLIS04FT - BALTIC STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS04FT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(16).
           05  SLIS-CREATED-TS            PIC X(26).
           05  SLIS-CARGO-CLASS           PIC X(4).
           05  SLIS-PERIL-CODE            PIC X(4).
           05  SLIS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIS-APPROVED-FLAG         PIC X.
           05  SLIS-PRIORITY              PIC S9(9) COMP.
           05  SLIS-FILLER          PIC X(33).
