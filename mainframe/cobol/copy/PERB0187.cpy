      * ==================================================================
      * COPYBOOK : PERB0187 - APAC BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB0187.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(10).
           05  PERB-LINE-COUNT            PIC S9(9) COMP.
           05  PERB-CARGO-CLASS           PIC X(4).
           05  PERB-VOYAGE-REF            PIC X(16).
           05  PERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERB-PORT-OF-LOADING       PIC X(5).
           05  PERB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERB-FILLER          PIC X(23).
