      * ==================================================================
      * COPYBOOK : LINF02G6 - NORDIC FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF02G6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(10).
           05  LINF-CREATED-TS            PIC X(26).
           05  LINF-STATUS-CODE           PIC X(3).
           05  LINF-PORT-OF-LOADING       PIC X(5).
           05  LINF-CARGO-CLASS           PIC X(4).
           05  LINF-CONTACT-EMAIL         PIC X(80).
           05  LINF-REMARKS               PIC X(120).
           05  LINF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-FILLER          PIC X(22).
