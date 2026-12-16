      * ==================================================================
      * COPYBOOK : AUDB07AW - IBERIA1BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB07AW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(12).
           05  AUDB-PORT-OF-LOADING       PIC X(5).
           05  AUDB-APPROVED-FLAG         PIC X.
           05  AUDB-PERIL-CODE            PIC X(4).
           05  AUDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDB-STATUS-CODE           PIC X(3).
           05  AUDB-INSURED-NAME          PIC X(60).
           05  AUDB-COUNTRY-CODE          PIC X(2).
           05  AUDB-FILLER          PIC X(24).
