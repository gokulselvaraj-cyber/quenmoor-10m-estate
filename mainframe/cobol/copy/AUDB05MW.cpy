      * ==================================================================
      * COPYBOOK : AUDB05MW - APAC1BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB05MW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(16).
           05  AUDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-TREATY-REF            PIC X(12).
           05  AUDB-PERIL-CODE            PIC X(4).
           05  AUDB-PRIORITY              PIC S9(9) COMP.
           05  AUDB-UPDATED-TS            PIC X(26).
           05  AUDB-CREATED-TS            PIC X(26).
           05  AUDB-CANCELLED-FLAG        PIC X.
           05  AUDB-FILLER          PIC X(24).
