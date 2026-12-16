      * ==================================================================
      * COPYBOOK : SURS050G - EMEA1STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS050G.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(12).
           05  SURS-CREATED-TS            PIC X(26).
           05  SURS-QUANTITY              PIC S9(9) COMP.
           05  SURS-UPDATED-TS            PIC X(26).
           05  SURS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURS-PORT-OF-DISCHARGE     PIC X(5).
           05  SURS-CONTACT-EMAIL         PIC X(80).
           05  SURS-COUNTRY-CODE          PIC X(2).
           05  SURS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURS-INSURED-NAME          PIC X(60).
           05  SURS-FILLER          PIC X(32).
