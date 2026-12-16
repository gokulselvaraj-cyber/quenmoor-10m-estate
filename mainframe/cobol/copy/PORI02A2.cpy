      * ==================================================================
      * COPYBOOK : PORI02A2 - NORDIC INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI02A2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(12).
           05  PORI-VOYAGE-REF            PIC X(16).
           05  PORI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORI-INSURED-NAME          PIC X(60).
           05  PORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORI-VESSEL-NAME           PIC X(40).
           05  PORI-SURVEYOR-REF          PIC X(12).
           05  PORI-TREATY-REF            PIC X(12).
           05  PORI-FILLER          PIC X(18).
