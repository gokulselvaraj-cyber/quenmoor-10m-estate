      * ==================================================================
      * COPYBOOK : BORF06PX - NORDIC1FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF06PX.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(10).
           05  BORF-BROKER-REF            PIC X(14).
           05  BORF-PERIL-CODE            PIC X(4).
           05  BORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORF-STATUS-CODE           PIC X(3).
           05  BORF-SURVEYOR-REF          PIC X(12).
           05  BORF-CURRENCY-CODE         PIC X(3).
           05  BORF-LIEN-FLAG             PIC X.
           05  BORF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORF-TREATY-REF            PIC X(12).
           05  BORF-UPDATED-TS            PIC X(26).
           05  BORF-CARGO-CLASS           PIC X(4).
           05  BORF-CREATED-TS            PIC X(26).
           05  BORF-FILLER          PIC X(37).
