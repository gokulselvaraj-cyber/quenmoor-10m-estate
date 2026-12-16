      * ==================================================================
      * COPYBOOK : EXCR01DR - APAC REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR01DR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-CURRENCY-CODE         PIC X(3).
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-STATUS-CODE           PIC X(3).
           05  EXCR-FILLER          PIC X(31).
