      * ==================================================================
      * COPYBOOK : SHII01CM - APAC INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII01CM.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(12).
           05  SHII-REMARKS               PIC X(120).
           05  SHII-QUANTITY              PIC S9(9) COMP.
           05  SHII-CARGO-CLASS           PIC X(4).
           05  SHII-APPROVED-FLAG         PIC X.
           05  SHII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-LIEN-FLAG             PIC X.
           05  SHII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHII-LINE-COUNT            PIC S9(9) COMP.
           05  SHII-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHII-FILLER          PIC X(38).
