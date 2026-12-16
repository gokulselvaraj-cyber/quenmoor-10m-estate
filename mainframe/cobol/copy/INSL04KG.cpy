      * ==================================================================
      * COPYBOOK : INSL04KG - LEVANT LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL04KG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-CONTACT-EMAIL         PIC X(80).
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-FILLER          PIC X(32).
