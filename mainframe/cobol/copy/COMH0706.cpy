      * ==================================================================
      * COPYBOOK : COMH0706 - NORDIC1HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH0706.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(10).
           05  COMH-CONTACT-EMAIL         PIC X(80).
           05  COMH-REMARKS               PIC X(120).
           05  COMH-UPDATED-TS            PIC X(26).
           05  COMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMH-PRIORITY              PIC S9(9) COMP.
           05  COMH-CARGO-CLASS           PIC X(4).
           05  COMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-TREATY-REF            PIC X(12).
           05  COMH-LIEN-FLAG             PIC X.
           05  COMH-CREATED-BY            PIC X(12).
           05  COMH-FILLER          PIC X(22).
