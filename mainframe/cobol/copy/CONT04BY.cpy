      * ==================================================================
      * COPYBOOK : CONT04BY - BALTIC TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT04BY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-APPROVED-FLAG         PIC X.
           05  CONT-UPDATED-TS            PIC X(26).
           05  CONT-CREATED-TS            PIC X(26).
           05  CONT-LINE-COUNT            PIC S9(9) COMP.
           05  CONT-SURVEYOR-REF          PIC X(12).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONT-FILLER          PIC X(38).
