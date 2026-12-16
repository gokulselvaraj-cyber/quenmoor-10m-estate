      * ==================================================================
      * COPYBOOK : SURS000G - STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS000G.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(10).
           05  SURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURS-APPROVED-FLAG         PIC X.
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURS-CREATED-TS            PIC X(26).
           05  SURS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURS-UPDATED-TS            PIC X(26).
           05  SURS-COUNTRY-CODE          PIC X(2).
           05  SURS-FILLER          PIC X(32).
