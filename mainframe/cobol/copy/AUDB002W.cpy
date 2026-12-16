      * ==================================================================
      * COPYBOOK : AUDB002W - BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB002W.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(16).
           05  AUDB-COUNTRY-CODE          PIC X(2).
           05  AUDB-CURRENCY-CODE         PIC X(3).
           05  AUDB-VESSEL-NAME           PIC X(40).
           05  AUDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDB-PRIORITY              PIC S9(9) COMP.
           05  AUDB-PERIL-CODE            PIC X(4).
           05  AUDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDB-SURVEYOR-REF          PIC X(12).
           05  AUDB-APPROVED-FLAG         PIC X.
           05  AUDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDB-FILLER          PIC X(24).
