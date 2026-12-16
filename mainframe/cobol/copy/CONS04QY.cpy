      * ==================================================================
      * COPYBOOK : CONS04QY - LEVANT STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS04QY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-CURRENCY-CODE         PIC X(3).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-BROKER-REF            PIC X(14).
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONS-COUNTRY-CODE          PIC X(2).
           05  CONS-CREATED-TS            PIC X(26).
           05  CONS-FILLER          PIC X(26).
