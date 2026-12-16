      * ==================================================================
      * COPYBOOK : PAYM02OS - NORDIC MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM02OS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(16).
           05  PAYM-REMARKS               PIC X(120).
           05  PAYM-VOYAGE-REF            PIC X(16).
           05  PAYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYM-PORT-OF-LOADING       PIC X(5).
           05  PAYM-CONTACT-EMAIL         PIC X(80).
           05  PAYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYM-QUANTITY              PIC S9(9) COMP.
           05  PAYM-FILLER          PIC X(20).
