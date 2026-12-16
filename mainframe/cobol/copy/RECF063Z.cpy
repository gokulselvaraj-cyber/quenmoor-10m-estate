      * ==================================================================
      * COPYBOOK : RECF063Z - APAC1FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF063Z.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(10).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-PORT-OF-DISCHARGE     PIC X(5).
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-CARGO-CLASS           PIC X(4).
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-VESSEL-NAME           PIC X(40).
           05  RECF-FILLER          PIC X(39).
