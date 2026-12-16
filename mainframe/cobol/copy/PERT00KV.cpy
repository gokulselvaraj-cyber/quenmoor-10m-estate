      * ==================================================================
      * COPYBOOK : PERT00KV - EMEA TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT00KV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(12).
           05  PERT-CREATED-TS            PIC X(26).
           05  PERT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERT-PRIORITY              PIC S9(9) COMP.
           05  PERT-STATUS-CODE           PIC X(3).
           05  PERT-UPDATED-TS            PIC X(26).
           05  PERT-CONTACT-EMAIL         PIC X(80).
           05  PERT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERT-VESSEL-NAME           PIC X(40).
           05  PERT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERT-FILLER          PIC X(23).
