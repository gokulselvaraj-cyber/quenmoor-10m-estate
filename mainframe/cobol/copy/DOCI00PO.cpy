      * ==================================================================
      * COPYBOOK : DOCI00PO - EMEA INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI00PO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(10).
           05  DOCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCI-EXPIRY-DATE           PIC 9(8).
           05  DOCI-EXPIRY-DATE-R REDEFINES DOCI-EXPIRY-DATE.
               10  DOCI-YYYY  PIC 9(4).
               10  DOCI-MM    PIC 99.
               10  DOCI-DD    PIC 99.
           05  DOCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-CREATED-TS            PIC X(26).
           05  DOCI-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCI-VESSEL-NAME           PIC X(40).
           05  DOCI-FILLER          PIC X(28).
