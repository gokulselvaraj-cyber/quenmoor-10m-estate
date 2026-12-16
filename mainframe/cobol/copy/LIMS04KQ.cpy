      * ==================================================================
      * COPYBOOK : LIMS04KQ - LEVANT STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS04KQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(16).
           05  LIMS-CONTACT-EMAIL         PIC X(80).
           05  LIMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMS-QUANTITY              PIC S9(9) COMP.
           05  LIMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMS-VESSEL-NAME           PIC X(40).
           05  LIMS-STATUS-CODE           PIC X(3).
           05  LIMS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMS-BROKER-REF            PIC X(14).
           05  LIMS-FILLER          PIC X(18).
