      * ==================================================================
      * COPYBOOK : INSS04H4 - LEVANT STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS04H4.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-FILLER          PIC X(32).
