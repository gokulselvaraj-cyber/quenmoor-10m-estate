      * ==================================================================
      * COPYBOOK : SURR06B4 - AMER1REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR06B4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-STATUS-CODE           PIC X(3).
           05  SURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURR-LIEN-FLAG             PIC X.
           05  SURR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURR-CONTACT-EMAIL         PIC X(80).
           05  SURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-CREATED-BY            PIC X(12).
           05  SURR-CREATED-TS            PIC X(26).
           05  SURR-FILLER          PIC X(32).
