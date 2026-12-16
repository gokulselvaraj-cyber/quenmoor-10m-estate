      * ==================================================================
      * COPYBOOK : RESI03PV - GULF INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI03PV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(16).
           05  RESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-CARGO-CLASS           PIC X(4).
           05  RESI-CREATED-BY            PIC X(12).
           05  RESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESI-CONTACT-EMAIL         PIC X(80).
           05  RESI-SURVEYOR-REF          PIC X(12).
           05  RESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESI-FILLER          PIC X(35).
