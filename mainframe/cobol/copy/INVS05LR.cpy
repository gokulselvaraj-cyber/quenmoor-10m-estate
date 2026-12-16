      * ==================================================================
      * COPYBOOK : INVS05LR - APAC1STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS05LR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(10).
           05  INVS-VESSEL-NAME           PIC X(40).
           05  INVS-REMARKS               PIC X(120).
           05  INVS-BROKER-REF            PIC X(14).
           05  INVS-STATUS-CODE           PIC X(3).
           05  INVS-PORT-OF-DISCHARGE     PIC X(5).
           05  INVS-TREATY-REF            PIC X(12).
           05  INVS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVS-COUNTRY-CODE          PIC X(2).
           05  INVS-CONTACT-EMAIL         PIC X(80).
           05  INVS-FILLER          PIC X(31).
