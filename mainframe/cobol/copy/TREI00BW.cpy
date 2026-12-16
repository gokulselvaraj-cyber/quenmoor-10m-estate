      * ==================================================================
      * COPYBOOK : TREI00BW - INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI00BW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-COUNTRY-CODE          PIC X(2).
           05  TREI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREI-PRIORITY              PIC S9(9) COMP.
           05  TREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREI-BROKER-REF            PIC X(14).
           05  TREI-INSURED-NAME          PIC X(60).
           05  TREI-FILLER          PIC X(36).
