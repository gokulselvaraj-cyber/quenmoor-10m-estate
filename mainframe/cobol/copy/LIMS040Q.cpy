      * ==================================================================
      * COPYBOOK : LIMS040Q - BALTIC STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS040Q.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(16).
           05  LIMS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMS-VOYAGE-REF            PIC X(16).
           05  LIMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMS-CONTACT-EMAIL         PIC X(80).
           05  LIMS-QUANTITY              PIC S9(9) COMP.
           05  LIMS-REMARKS               PIC X(120).
           05  LIMS-STATUS-CODE           PIC X(3).
           05  LIMS-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMS-BROKER-REF            PIC X(14).
           05  LIMS-UPDATED-TS            PIC X(26).
           05  LIMS-PRIORITY              PIC S9(9) COMP.
           05  LIMS-FILLER          PIC X(18).
