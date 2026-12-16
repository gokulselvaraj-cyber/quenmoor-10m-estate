      * ==================================================================
      * COPYBOOK : CERI00RB - EMEA INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI00RB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(10).
           05  CERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERI-VOYAGE-REF            PIC X(16).
           05  CERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERI-CURRENCY-CODE         PIC X(3).
           05  CERI-BROKER-REF            PIC X(14).
           05  CERI-LINE-COUNT            PIC S9(9) COMP.
           05  CERI-CREATED-TS            PIC X(26).
           05  CERI-STATUS-CODE           PIC X(3).
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-FILLER          PIC X(39).
