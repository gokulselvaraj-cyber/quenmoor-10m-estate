      * ==================================================================
      * COPYBOOK : DOCI02DO - NORDIC INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI02DO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(10).
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCI-TREATY-REF            PIC X(12).
           05  DOCI-CREATED-TS            PIC X(26).
           05  DOCI-INSURED-NAME          PIC X(60).
           05  DOCI-CURRENCY-CODE         PIC X(3).
           05  DOCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-FILLER          PIC X(28).
