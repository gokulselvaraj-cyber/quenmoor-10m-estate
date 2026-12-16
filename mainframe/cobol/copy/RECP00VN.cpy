      * ==================================================================
      * COPYBOOK : RECP00VN - EMEA PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP00VN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(12).
           05  RECP-EXPIRY-DATE           PIC 9(8).
           05  RECP-EXPIRY-DATE-R REDEFINES RECP-EXPIRY-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-PORT-OF-DISCHARGE     PIC X(5).
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECP-TREATY-REF            PIC X(12).
           05  RECP-BROKER-REF            PIC X(14).
           05  RECP-FILLER          PIC X(27).
