      * ==================================================================
      * COPYBOOK : PORS067Q - AMER1STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS067Q.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(12).
           05  PORS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORS-LIEN-FLAG             PIC X.
           05  PORS-CARGO-CLASS           PIC X(4).
           05  PORS-VESSEL-NAME           PIC X(40).
           05  PORS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORS-BROKER-REF            PIC X(14).
           05  PORS-PORT-OF-DISCHARGE     PIC X(5).
           05  PORS-FILLER          PIC X(30).
