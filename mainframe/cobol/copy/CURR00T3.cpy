      * ==================================================================
      * COPYBOOK : CURR00T3 - EMEA REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR00T3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(12).
           05  CURR-LIEN-FLAG             PIC X.
           05  CURR-PORT-OF-LOADING       PIC X(5).
           05  CURR-APPROVED-FLAG         PIC X.
           05  CURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURR-TREATY-REF            PIC X(12).
           05  CURR-REMARKS               PIC X(120).
           05  CURR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-LINE-COUNT            PIC S9(9) COMP.
           05  CURR-STATUS-CODE           PIC X(3).
           05  CURR-FILLER          PIC X(31).
