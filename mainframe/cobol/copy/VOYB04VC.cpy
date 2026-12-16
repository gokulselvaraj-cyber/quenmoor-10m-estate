      * ==================================================================
      * COPYBOOK : VOYB04VC - LEVANT BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB04VC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(10).
           05  VOYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-QUANTITY              PIC S9(9) COMP.
           05  VOYB-CURRENCY-CODE         PIC X(3).
           05  VOYB-TREATY-REF            PIC X(12).
           05  VOYB-REMARKS               PIC X(120).
           05  VOYB-SURVEYOR-REF          PIC X(12).
           05  VOYB-PERIL-CODE            PIC X(4).
           05  VOYB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYB-CREATED-BY            PIC X(12).
           05  VOYB-FILLER          PIC X(16).
