      * ==================================================================
      * COPYBOOK : QUOT080E - GULF1TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT080E.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(16).
           05  QUOT-CANCELLED-FLAG        PIC X.
           05  QUOT-QUANTITY              PIC S9(9) COMP.
           05  QUOT-LIEN-FLAG             PIC X.
           05  QUOT-BROKER-REF            PIC X(14).
           05  QUOT-LINE-COUNT            PIC S9(9) COMP.
           05  QUOT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOT-VESSEL-NAME           PIC X(40).
           05  QUOT-PERIL-CODE            PIC X(4).
           05  QUOT-CREATED-TS            PIC X(26).
           05  QUOT-FILLER          PIC X(30).
