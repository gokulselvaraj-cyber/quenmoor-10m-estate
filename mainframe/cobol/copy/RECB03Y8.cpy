      * ==================================================================
      * COPYBOOK : RECB03Y8 - BALTIC BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB03Y8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-PORT-OF-LOADING       PIC X(5).
           05  RECB-QUANTITY              PIC S9(9) COMP.
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-CREATED-TS            PIC X(26).
           05  RECB-PERIL-CODE            PIC X(4).
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECB-REMARKS               PIC X(120).
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-FILLER          PIC X(24).
