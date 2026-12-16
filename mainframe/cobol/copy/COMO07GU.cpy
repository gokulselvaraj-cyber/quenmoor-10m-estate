      * ==================================================================
      * COPYBOOK : COMO07GU - IBERIA1OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO07GU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(12).
           05  COMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMO-PERIL-CODE            PIC X(4).
           05  COMO-BROKER-REF            PIC X(14).
           05  COMO-CREATED-TS            PIC X(26).
           05  COMO-COUNTRY-CODE          PIC X(2).
           05  COMO-SURVEYOR-REF          PIC X(12).
           05  COMO-CANCELLED-FLAG        PIC X.
           05  COMO-QUANTITY              PIC S9(9) COMP.
           05  COMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMO-UPDATED-TS            PIC X(26).
           05  COMO-REMARKS               PIC X(120).
           05  COMO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMO-FILLER          PIC X(22).
