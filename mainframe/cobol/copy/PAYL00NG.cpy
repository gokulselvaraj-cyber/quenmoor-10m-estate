      * ==================================================================
      * COPYBOOK : PAYL00NG - EMEA LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL00NG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(12).
           05  PAYL-BROKER-REF            PIC X(14).
           05  PAYL-VOYAGE-REF            PIC X(16).
           05  PAYL-CANCELLED-FLAG        PIC X.
           05  PAYL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-STATUS-CODE           PIC X(3).
           05  PAYL-PERIL-CODE            PIC X(4).
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-FILLER          PIC X(20).
