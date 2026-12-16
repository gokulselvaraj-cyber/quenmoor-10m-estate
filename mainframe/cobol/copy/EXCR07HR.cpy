      * ==================================================================
      * COPYBOOK : EXCR07HR - IBERIA1REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR07HR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-STATUS-CODE           PIC X(3).
           05  EXCR-PERIL-CODE            PIC X(4).
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-LINE-COUNT            PIC S9(9) COMP.
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCR-SURVEYOR-REF          PIC X(12).
           05  EXCR-FILLER          PIC X(31).
