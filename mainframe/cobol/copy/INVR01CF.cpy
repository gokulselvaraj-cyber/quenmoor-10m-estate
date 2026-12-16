      * ==================================================================
      * COPYBOOK : INVR01CF - APAC REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR01CF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(10).
           05  INVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVR-CANCELLED-FLAG        PIC X.
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-REMARKS               PIC X(120).
           05  INVR-TREATY-REF            PIC X(12).
           05  INVR-LIEN-FLAG             PIC X.
           05  INVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVR-FILLER          PIC X(31).
