      * ==================================================================
      * COPYBOOK : LEDP01VD - AMER PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP01VD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(16).
           05  LEDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDP-LIEN-FLAG             PIC X.
           05  LEDP-PRIORITY              PIC S9(9) COMP.
           05  LEDP-VOYAGE-REF            PIC X(16).
           05  LEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDP-CONTACT-EMAIL         PIC X(80).
           05  LEDP-STATUS-CODE           PIC X(3).
           05  LEDP-CANCELLED-FLAG        PIC X.
           05  LEDP-CREATED-TS            PIC X(26).
           05  LEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDP-TREATY-REF            PIC X(12).
           05  LEDP-FILLER          PIC X(17).
