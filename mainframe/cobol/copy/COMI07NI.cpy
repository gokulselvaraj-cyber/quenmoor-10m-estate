      * ==================================================================
      * COPYBOOK : COMI07NI - IBERIA1INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI07NI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(10).
           05  COMI-CREATED-BY            PIC X(12).
           05  COMI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMI-SURVEYOR-REF          PIC X(12).
           05  COMI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMI-CONTACT-EMAIL         PIC X(80).
           05  COMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMI-REMARKS               PIC X(120).
           05  COMI-PORT-OF-LOADING       PIC X(5).
           05  COMI-FILLER          PIC X(22).
