      * ==================================================================
      * COPYBOOK : PAYM04CS - BALTIC MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM04CS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(16).
           05  PAYM-CANCELLED-FLAG        PIC X.
           05  PAYM-PRIORITY              PIC S9(9) COMP.
           05  PAYM-PERIL-CODE            PIC X(4).
           05  PAYM-CREATED-TS            PIC X(26).
           05  PAYM-SURVEYOR-REF          PIC X(12).
           05  PAYM-BROKER-REF            PIC X(14).
           05  PAYM-TREATY-REF            PIC X(12).
           05  PAYM-FILLER          PIC X(20).
