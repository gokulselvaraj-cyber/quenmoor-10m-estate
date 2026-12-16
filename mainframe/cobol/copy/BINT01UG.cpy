      * ==================================================================
      * COPYBOOK : BINT01UG - AMER TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT01UG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(12).
           05  BINT-BROKER-REF            PIC X(14).
           05  BINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINT-CREATED-TS            PIC X(26).
           05  BINT-CONTACT-EMAIL         PIC X(80).
           05  BINT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINT-TREATY-REF            PIC X(12).
           05  BINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINT-UPDATED-TS            PIC X(26).
           05  BINT-FILLER          PIC X(32).
