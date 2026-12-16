      * ==================================================================
      * COPYBOOK : RATS02SS - IBERIA STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS02SS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(10).
           05  RATS-CREATED-BY            PIC X(12).
           05  RATS-LIEN-FLAG             PIC X.
           05  RATS-QUANTITY              PIC S9(9) COMP.
           05  RATS-COUNTRY-CODE          PIC X(2).
           05  RATS-PRIORITY              PIC S9(9) COMP.
           05  RATS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATS-SURVEYOR-REF          PIC X(12).
           05  RATS-APPROVED-FLAG         PIC X.
           05  RATS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATS-FILLER          PIC X(20).
