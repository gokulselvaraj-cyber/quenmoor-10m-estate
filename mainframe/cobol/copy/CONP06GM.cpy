      * ==================================================================
      * COPYBOOK : CONP06GM - AMER1PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP06GM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-APPROVED-FLAG         PIC X.
           05  CONP-LINE-COUNT            PIC S9(9) COMP.
           05  CONP-PORT-OF-DISCHARGE     PIC X(5).
           05  CONP-LIEN-FLAG             PIC X.
           05  CONP-UPDATED-TS            PIC X(26).
           05  CONP-BROKER-REF            PIC X(14).
           05  CONP-CARGO-CLASS           PIC X(4).
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-FILLER          PIC X(38).
