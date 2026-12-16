      * ==================================================================
      * COPYBOOK : PORB0482 - BALTIC BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB0482.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(16).
           05  PORB-PORT-OF-LOADING       PIC X(5).
           05  PORB-CURRENCY-CODE         PIC X(3).
           05  PORB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORB-STATUS-CODE           PIC X(3).
           05  PORB-CREATED-BY            PIC X(12).
           05  PORB-CANCELLED-FLAG        PIC X.
           05  PORB-LINE-COUNT            PIC S9(9) COMP.
           05  PORB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORB-TREATY-REF            PIC X(12).
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-FILLER          PIC X(18).
