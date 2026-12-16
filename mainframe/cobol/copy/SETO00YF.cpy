      * ==================================================================
      * COPYBOOK : SETO00YF - EMEA OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO00YF.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(10).
           05  SETO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETO-REMARKS               PIC X(120).
           05  SETO-PORT-OF-LOADING       PIC X(5).
           05  SETO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-STATUS-CODE           PIC X(3).
           05  SETO-VOYAGE-REF            PIC X(16).
           05  SETO-SURVEYOR-REF          PIC X(12).
           05  SETO-FILLER          PIC X(31).
