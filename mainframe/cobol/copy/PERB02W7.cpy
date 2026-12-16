      * ==================================================================
      * COPYBOOK : PERB02W7 - IBERIA BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB02W7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(10).
           05  PERB-QUANTITY              PIC S9(9) COMP.
           05  PERB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERB-INSURED-NAME          PIC X(60).
           05  PERB-PRIORITY              PIC S9(9) COMP.
           05  PERB-PORT-OF-LOADING       PIC X(5).
           05  PERB-LIEN-FLAG             PIC X.
           05  PERB-PORT-OF-DISCHARGE     PIC X(5).
           05  PERB-FILLER          PIC X(23).
