      * ==================================================================
      * COPYBOOK : INSS0514 - EMEA1STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0514.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-APPROVED-FLAG         PIC X.
           05  INSS-PORT-OF-DISCHARGE     PIC X(5).
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-LIEN-FLAG             PIC X.
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSS-LINE-COUNT            PIC S9(9) COMP.
           05  INSS-FILLER          PIC X(32).
