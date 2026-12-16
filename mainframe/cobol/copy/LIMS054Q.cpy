      * ==================================================================
      * COPYBOOK : LIMS054Q - EMEA1STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS054Q.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(10).
           05  LIMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMS-STATUS-CODE           PIC X(3).
           05  LIMS-APPROVED-FLAG         PIC X.
           05  LIMS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-VESSEL-NAME           PIC X(40).
           05  LIMS-INSURED-NAME          PIC X(60).
           05  LIMS-FILLER          PIC X(18).
